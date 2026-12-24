#include "pch.h"
#include "CPlayerScript.h"
#include "Object.h"

#include "components.h"
#include "scripts.h"

#include "LevelMgr.h"
#include "AssetMgr.h"

CPlayerScript::CPlayerScript()
	: m_Dir(PLAYER_DIR::DOWN)
{
}

CPlayerScript::~CPlayerScript()
{
}

// 방향키 입력을 방향으로 변환, 입력이 없거나 서로 상쇄되면 (0, 0, 0)
Vec3 CPlayerScript::GetMoveDir()
{
	Vec3 vDir = Vec3(0.f, 0.f, 0.f);

	if (KEY_DOWN(KEY::UP))
		vDir.y += 1.f;
	if (KEY_DOWN(KEY::DOWN))
		vDir.y -= 1.f;
	if (KEY_DOWN(KEY::LEFT))
		vDir.x -= 1.f;
	if (KEY_DOWN(KEY::RIGHT))
		vDir.x += 1.f;

	return vDir;
}

// 바라보는 방향을 마지막으로 누른 방향키에 맞춘다
void CPlayerScript::UpdateDir()
{
	// PLAYER_DIR 순서와 같아야 한다
	const KEY arrKey[(UINT)PLAYER_DIR::END] = { KEY::DOWN, KEY::LEFT, KEY::UP, KEY::RIGHT };

	// 누르고 있는 방향키를 누른 순서대로 보관한다
	for (UINT i = 0; i < (UINT)PLAYER_DIR::END; ++i)
	{
		if (KEY_PRESSED(arrKey[i]))
			m_PressedDir.push_back((PLAYER_DIR)i);
		else if (!(KEY_DOWN(arrKey[i])))
			m_PressedDir.remove((PLAYER_DIR)i);
	}

	// 모두 뗐으면 마지막 방향을 유지한다
	if (!m_PressedDir.empty())
		m_Dir = m_PressedDir.back();
}

void CPlayerScript::Tick()
{
	UpdateDir();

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


