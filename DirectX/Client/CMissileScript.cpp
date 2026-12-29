#include "pch.h"
#include "CMissileScript.h"

#include "Object.h"
#include "CEffectScript.h"
#include "AssetMgr.h"
#include "LevelMgr.h"
#include "RenderMgr.h"
#include "TaskMgr.h"
#include <cmath>

CMissileScript::CMissileScript()
	: m_MoveDir(0.f, 1.f, 0.f)
	, m_TargetDir(0.f, 0.f, 0.f)
	, m_Speed(300.f)
	, m_TurnSpeed(XM_PIDIV2)
	, m_Life(5.f)
	, m_ElapsedTime(0.f)
	, m_DetectRange(500.f)
	, m_SearchInterval(0.5f)
	, m_SearchTime(0.f)
{}

CMissileScript::~CMissileScript()
{}

static Vec3 GetTargetPos(const Ptr<Object>& _Target)
{
	if (nullptr != _Target->GetParent().Get())
		return _Target->Transform()->GetWorldMat().Translation();

	return _Target->Transform()->GetLocalPos();
}

void CMissileScript::FindTarget()
{
	vector<Ptr<Object>> vecTarget;
	LevelMgr::GetInst()->FindObjectsByLayer(MONSTER_LAYER, vecTarget);

	Vec3 vPos = Transform()->GetLocalPos();
	float fMinDistSq = m_DetectRange * m_DetectRange;
	for (size_t i = 0; i < vecTarget.size(); ++i)
	{
		Ptr<Object>& pTarget = vecTarget[i];
		if (!IsValid(pTarget) || pTarget.Get() == GetOwner() || nullptr == pTarget->Transform().Get())
			continue;

		float fDistSq = (GetTargetPos(pTarget) - vPos).LengthSquared();
		if (fDistSq <= fMinDistSq)
		{
			fMinDistSq = fDistSq;
			m_Target = pTarget;
		}
	}
}

bool CMissileScript::TurnToTarget()
{
	float fRemainLife = m_Life - m_ElapsedTime;
	float fTurnRate = 1.f + 0.5f * (m_ElapsedTime / fRemainLife);
	float fMaxAngle = m_TurnSpeed * fTurnRate * DT;
	Vec3 vAxis = m_MoveDir.Cross(m_TargetDir);
	float fAngle = atan2f(vAxis.Length(), m_MoveDir.Dot(m_TargetDir));

	if (fAngle <= fMaxAngle)
	{
		m_MoveDir = m_TargetDir;
		return true;
	}

	// Opposite directions have no unique rotation axis.
	if (vAxis.LengthSquared() == 0.f)
	{
		vAxis = m_MoveDir.Cross(Vec3(1.f, 0.f, 0.f));
		if (vAxis.LengthSquared() == 0.f)
			vAxis = Vec3(0.f, 0.f, 1.f);
	}

	vAxis.Normalize();
	m_MoveDir = m_MoveDir * cosf(fMaxAngle) + vAxis.Cross(m_MoveDir) * sinf(fMaxAngle);
	m_MoveDir.Normalize();
	return false;
}

void CMissileScript::Explode()
{
	Ptr<Object> pEffect = new Object;
	pEffect->SetName(L"MissileExplosion");
	pEffect->AddComponent(new CTransform);
	pEffect->AddComponent(new CFlipbookRender);
	pEffect->AddComponent(new CEffectScript);

	pEffect->Transform()->SetLocalPos(Transform()->GetLocalPos());
	pEffect->Transform()->SetLocalScale(Vec3(150.f, 150.f, 1.f));
	pEffect->GetComponent<CFlipbookRender>()->AddFlipbook(FIND(AFlipbook, L"\\Flipbook\\MissileExplosion.flipbook"));

	TaskMgr::GetInst()->AddTask(TASK_TYPE::CREATE_OBJECT, GetOwner()->GetLayerIdx(), pEffect);
	TaskMgr::GetInst()->DeleteObject(GetOwner());
}

void CMissileScript::Tick()
{
	m_ElapsedTime += DT;
	if (m_ElapsedTime >= m_Life)
	{
		Explode();
		return;
	}

	Vec3 vPos = Transform()->GetLocalPos();
	float fStep = m_Speed * DT;

	if (IsValid(m_Target) && (GetTargetPos(m_Target) - vPos).LengthSquared() > m_DetectRange * m_DetectRange)
		m_Target = nullptr;

	if (nullptr == m_Target.Get())
	{
		m_SearchTime -= DT;
		if (m_SearchTime <= 0.f)
		{
			FindTarget();
			m_SearchTime = m_SearchInterval;
		}
	}

	if (nullptr != m_Target.Get())
	{
		Vec3 vTargetPos = GetTargetPos(m_Target);
		m_TargetDir = vTargetPos - vPos;
		float fDist = m_TargetDir.Length();
		if (fDist == 0.f)
		{
			Explode();
			return;
		}

		m_TargetDir.Normalize();
		bool bAligned = TurnToTarget();

		if (bAligned && fDist <= fStep)
		{
			Transform()->SetLocalPos(vTargetPos);
			Explode();
			return;
		}
	}

	vPos += m_MoveDir * fStep;
	Transform()->SetLocalPos(vPos);

	float fDiameter = m_DetectRange * 2.f;
	Matrix matWorld = XMMatrixScaling(fDiameter, fDiameter, 1.f) * XMMatrixTranslationFromVector(vPos);
	RenderMgr::GetInst()->DrawDebugShape(DEBUG_SHAPE::CIRCLE, matWorld, Vec4(0.f, 0.f, 1.f, 1.f));


	// The missile sprite points along local +Y.
	if (m_MoveDir.x != 0.f || m_MoveDir.y != 0.f)
		Transform()->SetLocalRot(Vec3(0.f, 0.f, atan2f(-m_MoveDir.x, m_MoveDir.y)));
}
