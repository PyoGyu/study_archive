#include "pch.h"
#include "CPlayerScript.h"
#include "Object.h"

#include "LevelMgr.h"

CPlayerScript::CPlayerScript()
{
}

CPlayerScript::~CPlayerScript()
{
}


void CPlayerScript::Tick()
{
	Vec3 vPos = GetOwner()->Transform()->GetPos();
	Vec3 vRot = GetOwner()->Transform()->GetRot();

	// 키 입력이 들어오면, 자신을 소유한 object를 움직인다. 
	if (KEY_DOWN(KEY::UP))
	{
		vPos.y += DT * 100.f;
	}
	if (KEY_DOWN(KEY::DOWN))
	{
		vPos.y -= DT * 100.f;
	}
	if (KEY_DOWN(KEY::LEFT))
	{
		vPos.x -= DT * 100.f;
	}
	if (KEY_DOWN(KEY::RIGHT))
	{
		vPos.x += DT * 100.f;
	}

	if (KEY_DOWN(KEY::Z))
	{
		vRot.z += DT * XM_PI;
		vPos.z += DT * 500.f;
	}

	GetOwner()->Transform()->SetPos(vPos);
	GetOwner()->Transform()->SetRot(vRot);

	if (KEY_PRESSED(KEY::SPACE))
	{
		vPos.y += DT * 500.f;
		Vec3 oPos = vPos;
		Vec3 oScale = (Vec3(50.f, 50.f, 1.f));
		LevelMgr::GetInst()->AddObject(oPos, oScale, L"Rocket", L"RocketMesh");
	}
}


