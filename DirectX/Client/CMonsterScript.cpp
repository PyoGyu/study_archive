#include "pch.h"
#include "CMonsterScript.h"

#include "CTransform.h"

CMonsterScript::CMonsterScript()
	: m_CenterX(0.f)
	, m_MoveSpeed(200.f)
	, m_MoveDir(1.f)
{}

CMonsterScript::~CMonsterScript()
{}

void CMonsterScript::Begin()
{
	m_CenterX = Transform()->GetLocalPos().x;
}

void CMonsterScript::Tick()
{
	Vec3 vPos = Transform()->GetLocalPos();
	vPos.x += m_MoveDir * m_MoveSpeed * DT;

	const float fLeft = m_CenterX - 500.f;
	const float fRight = m_CenterX + 500.f;

	if (vPos.x >= fRight)
	{
		vPos.x = fRight - (vPos.x - fRight);
		m_MoveDir = -1.f;
	}
	else if (vPos.x <= fLeft)
	{
		vPos.x = fLeft + (fLeft - vPos.x);
		m_MoveDir = 1.f;
	}

	Transform()->SetLocalPos(vPos);
}
