#include "pch.h"
#include "CCollider2D.h"

#include "Object.h"
#include "RenderMgr.h"
#include "CollisionMgr.h"

CCollider2D::OverlapDelegate::OverlapDelegate(CCollider2D* _Collider)
	: m_Collider(_Collider)
{
}

void CCollider2D::OverlapDelegate::Broadcast(CCollider2D* _Other)
{
	if (nullptr == m_Collider->GetOwner())
		return;

	const size_t iCount = m_vecBinding.size();
	for (size_t i = 0; i < iCount; ++i)
	{
		auto callback = m_vecBinding[i].Callback;
		callback(_Other);
	}
}

CCollider2D::CCollider2D()
	: Component(COMPONENT_TYPE::COLLIDER2D)
	, m_Scale(1.f, 1.f)
	, m_CollisionCount(0)
	, OnBeginOverlap(this)
	, OnOverlap(this)
	, OnEndOverlap(this)
{
}

CCollider2D::~CCollider2D()
{
}

void CCollider2D::FinalTick()
{
	Ptr<CTransform> pTransform = GetOwner()->Transform();
	if (nullptr == pTransform.Get())
		return;

	// 충돌체 영역을 디버그 랜더링으로 그리기 요청
	Matrix matScale = XMMatrixScaling(m_Scale.x, m_Scale.y, 1.f);
	m_matWorld = matScale * pTransform->GetWorldMat();

	if (m_CollisionCount)
		RenderMgr::GetInst()->DrawDebugShape(DEBUG_SHAPE::RECT, m_matWorld, Vec4(1.f, 0.f, 0.f, 1.f));
	else
		RenderMgr::GetInst()->DrawDebugShape(DEBUG_SHAPE::RECT, m_matWorld, Vec4(0.f, 1.f, 0.f, 1.f));

	// 충돌체 자신을 충돌 매니저에 자기 레이어 번호에 맞는 위치에 등록
	CollisionMgr::GetInst()->RegisterCollider(GetOwner()->GetLayerIdx(), this);
}


void CCollider2D::BeginOverlap(CCollider2D* _Other)
{
	++m_CollisionCount;
	OnBeginOverlap.Broadcast(_Other);
}

void CCollider2D::Overlap(CCollider2D* _Other)
{
	OnOverlap.Broadcast(_Other);
}

void CCollider2D::EndOverlap(CCollider2D* _Other)
{
	--m_CollisionCount;
	OnEndOverlap.Broadcast(_Other);
}
