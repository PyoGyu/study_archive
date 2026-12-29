#include "pch.h"
#include "CollisionMgr.h"
#include <cmath>

CollisionMgr::CollisionMgr()
	: m_Matrix{}
{
}

CollisionMgr::~CollisionMgr()
{
}

void CollisionMgr::SetLayerCollision(UINT _Left, UINT _Right, bool _Enable)
{
	if (_Left >= MAX_LAYER || _Right >= MAX_LAYER)
		return;

	if (_Left > _Right)
		std::swap(_Left, _Right);

	UINT iBit = 1u << _Right;
	if (_Enable)
		m_Matrix[_Left] |= iBit;
	else
		m_Matrix[_Left] &= ~iBit;
}

void CollisionMgr::RegisterCollider(UINT _LayerIdx, CCollider2D* _Collider)
{
	if (_LayerIdx >= MAX_LAYER || nullptr == _Collider)
		return;

	m_vecCollider[_LayerIdx].push_back(_Collider);
}

void CollisionMgr::Progress()
{
	for (UINT i = 0; i < MAX_LAYER; ++i)
	{
		if (m_vecCollider[i].empty())
			continue;

		for (UINT j = i; j < MAX_LAYER; ++j)
		{
			if (m_Matrix[i] & (1u << j))
				CheckLayer(i, j);
		}

		// Only the upper triangle is used. Later rows no longer need this layer.
		m_vecCollider[i].clear();
	}
}

void CollisionMgr::CheckLayer(UINT _Left, UINT _Right)
{
	const vector<CCollider2D*>& vecLeft = m_vecCollider[_Left];
	const vector<CCollider2D*>& vecRight = m_vecCollider[_Right];

	for (size_t i = 0; i < vecLeft.size(); ++i)
	{
		size_t iStart = _Left == _Right ? i + 1 : 0;
		for (size_t j = iStart; j < vecRight.size(); ++j)
		{
			UpdateOverlap(vecLeft[i], vecRight[j]);
		}
	}
}

void CollisionMgr::UpdateOverlap(CCollider2D* _Left, CCollider2D* _Right)
{
	if (_Left->GetID() > _Right->GetID())
		std::swap(_Left, _Right);

	tCollisionID id = { { _Left->GetID(), _Right->GetID() } };
	bool bDead = _Left->GetOwner()->IsDead() || _Right->GetOwner()->IsDead();
	if (!bDead && IsCollision(_Left, _Right))
	{
		bool& bOverlap = m_mapOverlap[id.Key];
		if (bOverlap)
		{
			_Left->Overlap(_Right);
			_Right->Overlap(_Left);
		}
		else
		{
			bOverlap = true;
			_Left->BeginOverlap(_Right);
			_Right->BeginOverlap(_Left);
		}
	}
	else if (m_mapOverlap.erase(id.Key))
	{
		_Left->EndOverlap(_Right);
		_Right->EndOverlap(_Left);
	}
}

bool CollisionMgr::IsCollision(const CCollider2D* _Left, const CCollider2D* _Right) const
{
	const Matrix& matLeft = _Left->m_matWorld;
	const Matrix& matRight = _Right->m_matWorld;

	// Project both unit rectangles onto the normals of their transformed edges.
	Vec2 vEdge[4] = {
		Vec2(matLeft._11, matLeft._12), Vec2(matLeft._21, matLeft._22),
		Vec2(matRight._11, matRight._12), Vec2(matRight._21, matRight._22)
	};
	Vec2 vDiff(matRight._41 - matLeft._41, matRight._42 - matLeft._42);

	if (vEdge[0].x * vEdge[1].y == vEdge[0].y * vEdge[1].x
		|| vEdge[2].x * vEdge[3].y == vEdge[2].y * vEdge[3].x)
		return false;

	for (int i = 0; i < 4; ++i)
	{
		Vec2 vAxis(-vEdge[i].y, vEdge[i].x);
		float fRadius = 0.f;
		for (int j = 0; j < 4; ++j)
			fRadius += fabsf(vEdge[j].Dot(vAxis)) * 0.5f;

		if (fabsf(vDiff.Dot(vAxis)) > fRadius)
			return false;
	}

	return true;
}
