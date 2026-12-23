#include "pch.h"
#include "CCamMoveScript.h"

#include "Object.h"
#include "KeyMgr.h"

CCamMoveScript::CCamMoveScript()
	:m_CamMoveSpeed(500.f)
{
}

CCamMoveScript::~CCamMoveScript()
{
}

void CCamMoveScript::Tick()
{
	//Move2D();
	Move3D();
}

void CCamMoveScript::Move2D()
{
	Vec3 vPos = Transform()->GetLocalPos();
	Vec3 vRot = Transform()->GetLocalRot();

	if (KEY_DOWN(KEY::W))
		vPos.y += DT * 200.f;
	if (KEY_DOWN(KEY::S))
		vPos.y -= DT * 200.f;
	if (KEY_DOWN(KEY::A))
		vPos.x -= DT * 200.f;
	if (KEY_DOWN(KEY::D))
		vPos.x += DT * 200.f;

	if (KEY_DOWN(KEY::Q))
		vRot.y += DT * XM_PI;
	if (KEY_DOWN(KEY::E))
		vRot.y -= DT * XM_PI;

	Transform()->SetLocalPos(vPos);
	Transform()->SetLocalRot(vRot);
}

void CCamMoveScript::Move3D()
{
	Vec3 vFront = Transform()->GetDir(DIR::FRONT);
	Vec3 vRight = Transform()->GetDir(DIR::RIGHT);

	Vec3 vCurPos = Transform()->GetLocalPos();
	Vec3 vRot = Transform()->GetLocalRot();

	if (KEY_DOWN(KEY::W))
		vCurPos += vFront * m_CamMoveSpeed * DT;
	if (KEY_DOWN(KEY::S))
		vCurPos += -vFront * m_CamMoveSpeed * DT;
	if (KEY_DOWN(KEY::D))
		vCurPos += vRight * m_CamMoveSpeed * DT;
	if (KEY_DOWN(KEY::A))
		vCurPos += -vRight * m_CamMoveSpeed * DT;

	if (KEY_DOWN(KEY::RBTN))
	{
		Vec2 vDir = KeyMgr::GetInst()->GetMouseDir();

		vRot.y += vDir.x * XM_PI * DT; // x축 방향으로 180도(반원)기준 프레임 동안 얼마나 이동할건지.
		vRot.x += vDir.y * XM_PI * DT;
	}

	Transform()->SetLocalPos(vCurPos);
	Transform()->SetLocalRot(vRot);
}


