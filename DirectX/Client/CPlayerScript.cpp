#include "pch.h"
#include "CPlayerScript.h"
#include "Object.h"

#include "components.h"
#include "scripts.h"

#include "LevelMgr.h"
#include "AssetMgr.h"

CPlayerScript::CPlayerScript()
{
}

CPlayerScript::~CPlayerScript()
{
}


void CPlayerScript::Tick()
{
	Vec3 vPos = GetOwner()->Transform()->GetLocalPos();
	Vec3 vRot = GetOwner()->Transform()->GetLocalRot();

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

	if (KEY_PRESSED(KEY::SPACE))
	{
		// 미사일 발사
		// 미사일 역할을 수행할 또 다른 오브젝트를 생성
		Ptr<Object> pRocketObj = new Object;
		pRocketObj->AddComponent(new CTransform);
		pRocketObj->AddComponent(new CMeshRender);
		pRocketObj->AddComponent(new CRocketScript);

		pRocketObj->GetRender()->SetMesh(FIND(AMesh, L"CircleMesh"));
		pRocketObj->GetRender()->SetMtrl(FIND(AMaterial, L"Std2DMtrl"));

		Vec3 vRocketPos = Transform()->GetLocalPos();
		vRocketPos.y += Transform()->GetLocalScale().y / 2.f;
		pRocketObj->Transform()->SetLocalPos(vRocketPos);
		pRocketObj->Transform()->SetLocalScale(Vec3(50.f, 50.f, 1.f));

		// 생성한 오브젝트를 레벨에 AddObject
		Ptr<ALevel> pCurLevel = LevelMgr::GetInst()->GetCurrentLevel();
		pCurLevel->AddObject(0, pRocketObj);
	}

	GetOwner()->Transform()->SetLocalPos(vPos);
	GetOwner()->Transform()->SetLocalRot(vRot);
}


