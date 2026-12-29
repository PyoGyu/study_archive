#include "pch.h"
#include "CPlayerScript.h"
#include "Object.h"

#include "components.h"
#include "scripts.h"

#include "TaskMgr.h"
#include "AssetMgr.h"
#include "CCollider2D.h"

CPlayerScript::CPlayerScript()
	: m_MoveDir(PLAYER_DIR::SOUTH)
	, m_MoveSpeed(100.f)
{
}

CPlayerScript::~CPlayerScript()
{
}

void CPlayerScript::Begin()
{
	Ptr<CCollider2D> pCollider = GetOwner()->GetComponent<CCollider2D>();
	if (nullptr != pCollider.Get())
		pCollider->OnBeginOverlap.AddDynamic(this, &CPlayerScript::BeginOverlap);
}

void CPlayerScript::Tick()
{
	Vec3 vPos = GetOwner()->Transform()->GetLocalPos();
	Vec3 vRot = GetOwner()->Transform()->GetLocalRot();

	if (KEY_DOWN(KEY::Z))
	{
		vRot.z += DT * XM_PI;
		vPos.z += DT * 500.f;
	}	

	if (KEY_PRESSED(KEY::SPACE))
	{
		// 미사일 발사
		// 미사일 역할을 수행할 또 다른 오브젝트를 생성
		Ptr<Object> pMissile = new Object;
		pMissile->SetName(L"Missile");
		pMissile->AddComponent(new CTransform);
		pMissile->AddComponent(new CSpriteRender);
		pMissile->AddComponent(new CMissileScript);

		pMissile->Transform()->SetLocalPos(vPos);
		pMissile->Transform()->SetLocalScale(Vec3(32.f, 41.f, 1.f));
		pMissile->GetRender()->SetMtrl(GetOwner()->GetRender()->GetMtrl());
		pMissile->GetComponent<CSpriteRender>()->SetSprite(FIND(ASprite, L"\\Sprite\\Missile.sprite"));


		TaskMgr::GetInst()->AddTask(TASK_TYPE::CREATE_OBJECT, GetOwner()->GetLayerIdx(), pMissile);
	}

	GetOwner()->Transform()->SetLocalPos(vPos);
	GetOwner()->Transform()->SetLocalRot(vRot);
}

void CPlayerScript::BeginOverlap(CCollider2D* _Other)
{
	int a = 0;
}
