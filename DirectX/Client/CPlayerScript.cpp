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
	if (KEY_DOWN(KEY::W))
	{
		vPos.y += DT * 2.f;
	}
	if (KEY_DOWN(KEY::S))
	{
		vPos.y -= DT * 2.f;
	}
	if (KEY_DOWN(KEY::A))
	{
		vPos.x -= DT * 2.f;
	}
	if (KEY_DOWN(KEY::D))
	{
		vPos.x += DT * 2.f;
	}

	if (KEY_DOWN(KEY::Z))
	{
		vRot.z += DT * XM_PI;
	}

	GetOwner()->Transform()->SetPos(vPos);
	GetOwner()->Transform()->SetRot(vRot);

	if (KEY_PRESSED(KEY::SPACE))
	{
		vPos.y += DT * 4.f;
		Vec3 oPos = vPos;
		Vec3 oScale = (Vec3(0.2f, 0.2f, 1.f));
		LevelMgr::GetInst()->AddObject(oPos, oScale, L"Rocket", L"RocketMesh");
	}
}


