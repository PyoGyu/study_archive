#include "pch.h"
#include "LevelMgr.h"

#include "components.h"
#include "scripts.h"

#include "AssetMgr.h"

LevelMgr::LevelMgr()
{
}

LevelMgr::~LevelMgr()
{
}

void LevelMgr::Init()
{
	// 레벨 하나를 생성
	m_CurLevel = new ALevel;

	// 물체생성
	Ptr<Object> p_Object = nullptr;

	// 메인 카메라
	p_Object = new Object;
	p_Object->SetName(L"MainCamera");
	p_Object->AddComponent(new CTransform);
	p_Object->AddComponent(new CCamera);
	p_Object->AddComponent(new CCamMoveScript);

	p_Object->Transform()->SetLocalPos(Vec3(0.f, 0.f, 0.f));

	// 카메라를 메인카메라로 지정
	p_Object->GetComponent<CCamera>()->SetPriority(0);
	p_Object->GetComponent<CCamera>()->SetProjType(PROJ_TYPE::PERSPECTIVE);
	p_Object->GetComponent<CCamera>()->SetFar(10000.f);

	m_CurLevel->AddObject(0, p_Object);


	Ptr<AMaterial> pMtrl = FIND(AMaterial, L"Std2DMtrl");
	pMtrl->SetTexture(TEX_PARAM::TEX_0, LOAD(ATexture, L"\\Texture\\Link.png"));


	// 1번 오브젝트
	Ptr<Object> Parent = new Object;
	Parent->SetName(L"Player");
	Parent->AddComponent(new CTransform);
	Parent->AddComponent(new CSpriteRender);
	Parent->AddComponent(new CPlayerScript);

	Parent->Transform()->SetLocalPos(Vec3(0.f, 0.f, 400.f));
	Parent->Transform()->SetLocalScale(Vec3(100.f, 100.f, 1.f));

	Parent->GetComponent<CSpriteRender>()->SetSprite(FIND(ASprite, L"\\Sprite\\Link_Idle_S_0.sprite"));


	// 2번 오브젝트
	Ptr<Object> Child = new Object;
	Child->SetName(L"SubPlayer");
	Child->AddComponent(new CTransform);
	Child->AddComponent(new CMeshRender);

	Child->Transform()->SetLocalPos(Vec3(5.f, 0.f, 0.f));
	Child->Transform()->SetLocalScale(Vec3(2.f, 2.f, 1.f));

	Child->GetRender()->SetMesh(FIND(AMesh, L"RectMesh"));
	Child->GetRender()->SetMtrl(FIND(AMaterial, L"Std2DMtrl"));

	Parent->AddChild(Child);
	m_CurLevel->AddObject(0, Parent);


	// 레벨 플레이 시작
	m_CurLevel->Begin();
}

void LevelMgr::Progress()
{
	m_CurLevel->Deregister();

	// 레벨안에 있는 물체들이 동작 수행
	m_CurLevel->Tick();

	// 레벨안에 있는 물체들 마무리 작업
	m_CurLevel->FinalTick();
}

void LevelMgr::Render()
{
	m_CurLevel->Render();
}