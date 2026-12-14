#include "pch.h"
#include "LevelMgr.h"

#include "CTransform.h"
#include "CMeshRender.h"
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
	Ptr<Object> p_Object = new Object;

	// 1번 오브젝트
	p_Object->AddComponent(new CTransform);
	p_Object->AddComponent(new CMeshRender);

	p_Object->Transform()->SetScale(Vec3(0.3f, 0.3f, 0.3f));

	//g_Object->GetRender()->SetMesh((AMesh*)AssetMgr::GetInst()->FindAsset(ASSET_TYPE::MESH, L"RectMesh").Get());
	p_Object->GetRender()->SetMesh(FIND(AMesh, L"RectMesh"));
	p_Object->GetRender()->SetShader(FIND(AGraphicShader, L"Test1Shader"));

	m_CurLevel->AddObject(0, p_Object);

	// 2번 오브젝트
	p_Object = new Object;
	p_Object->AddComponent(new CTransform);
	p_Object->AddComponent(new CMeshRender);

	p_Object->Transform()->SetPos(Vec3(1.1f, 0.f, 0.f));
	p_Object->Transform()->SetScale(Vec3(0.5f, 0.5f, 1.f));

	p_Object->GetRender()->SetMesh(FIND(AMesh, L"RectMesh"));
	p_Object->GetRender()->SetShader(FIND(AGraphicShader, L"Test2Shader"));

	m_CurLevel->AddObject(0, p_Object);
}

void LevelMgr::Progress()
{
	if (nullptr == m_CurLevel)
		return;

	// 레벨안에 있는 물체들이 동작 수행
	m_CurLevel->Tick();

	// 레벨안에 있는 물체들 마무리 작업
	m_CurLevel->FinalTick();
}

void LevelMgr::Render()
{
	m_CurLevel->Render();
}
