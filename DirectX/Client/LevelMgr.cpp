#include "pch.h"
#include "LevelMgr.h"

#include "components.h"
#include "scripts.h"
#include "PlayerIdleState.h"
#include "PlayerMoveState.h"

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
	Parent->AddComponent(new CFlipbookRender);
	Parent->AddComponent(new CPlayerScript);

	Parent->Transform()->SetLocalPos(Vec3(0.f, 0.f, 400.f));
	Parent->Transform()->SetLocalScale(Vec3(100.f, 100.f, 1.f));

	Ptr<CFlipbookRender> pFlipbookRender = Parent->GetComponent<CFlipbookRender>();

	// 0 ~ 3번 : Idle, 4 ~ 7번 : Move (방향은 PLAYER_DIR 순서)
	const wstring strMotion[] = { L"Idle", L"Move" };
	const wstring strDir[] = { L"S", L"W", L"N", L"E" };
	for (const wstring& Motion : strMotion)
	{
		for (const wstring& Dir : strDir)
		{
			pFlipbookRender->AddFlipbook(FIND(AFlipbook, L"\\Flipbook\\Link_" + Motion + L"_" + Dir + L".flipbook"));
		}
	}

	Ptr<CStateMachine> pStateMachine = new CStateMachine;
	Parent->AddComponent(pStateMachine.Get());
	pStateMachine->AddState(STATE_TYPE::IDLE, new PlayerIdleState);
	pStateMachine->AddState(STATE_TYPE::MOVE, new PlayerMoveState);

	// 바로 Enter 가 실행되므로 컴포넌트와 플립북을 모두 연결한 뒤에 호출해야 한다
	pStateMachine->ChangeState(STATE_TYPE::IDLE);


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