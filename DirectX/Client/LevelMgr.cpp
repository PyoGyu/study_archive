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
	pMtrl->SetTexture(TEX_PARAM::TEX_0, LOAD(ATexture, L"\\Texture\\Character.png"));


	// 1번 오브젝트
	Ptr<Object> Parent = new Object;
	Parent->SetName(L"Player");
	Parent->AddComponent(new CTransform);
	Parent->AddComponent(new CMeshRender);
	Parent->AddComponent(new CPlayerScript);

	Parent->Transform()->SetLocalPos(Vec3(0.f, 0.f, 500.f));
	Parent->Transform()->SetLocalScale(Vec3(100.f, 100.f, 1.f));

	//g_Object->GetRender()->SetMesh((AMesh*)AssetMgr::GetInst()->FindAsset(ASSET_TYPE::MESH, L"RectMesh").Get());
	Parent->GetRender()->SetMesh(FIND(AMesh, L"RectMesh")); //circleMesh
	Parent->GetRender()->SetMtrl(FIND(AMaterial, L"Std2DMtrl"));


	// 2번 오브젝트
	Ptr<Object> Child = new Object;
	Child->SetName(L"SubPlayer");
	Child->AddComponent(new CTransform);
	Child->AddComponent(new CMeshRender);

	Child->Transform()->SetLocalPos(Vec3(500.f, 200.f, 500.f));
	Child->Transform()->SetLocalScale(Vec3(150.f, 150.f, 1.f));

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

//void LevelMgr::AddObject(Vec3 _Pos, Vec3 _Scale, wstring _name, wstring _MeshName)
//{
//	Ptr<Object> p_Object = nullptr;
//
//	// 3번 오브젝트 과제 로켓 
//	p_Object = new Object;
//	p_Object->SetName(_name);
//	p_Object->AddComponent(new CTransform);
//	p_Object->AddComponent(new CMeshRender);
//	p_Object->AddComponent(new CRocketScript);
//
//	// 이걸 플레이어 모리 위로 옮겨야 됨
//	p_Object->Transform()->SetLocalPos(_Pos);
//	p_Object->Transform()->SetLocalScale(_Scale);
//	p_Object->GetRender()->SetMesh(FIND(AMesh, _MeshName));
//	p_Object->GetRender()->SetMtrl(FIND(AMaterial, L"Std2DMtrl"));
//
//	m_CurLevel->AddObject(0, p_Object);
//}
