#include "pch.h"
#include "LevelMgr.h"

#include "components.h"
#include "scripts.h"
#include "PlayerState.h"

#include "AssetMgr.h"
#include "CollisionMgr.h"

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
	p_Object->GetComponent<CCamera>()->SetProjType(PROJ_TYPE::ORTHOGRAPHIC);
	p_Object->GetComponent<CCamera>()->SetFar(10000.f);

	m_CurLevel->AddObject(0, p_Object);


	/*Ptr<AMaterial> pMtrl = FIND(AMaterial, L"Std2DMtrl");
	pMtrl->SetTexture(TEX_PARAM::TEX_0, LOAD(ATexture, L"\\Texture\\link.png"));
	pMtrl->Save(L"\\Material\\Std2DMtrl.mtrl");*/


	// 1번 오브젝트
	Ptr<Object> Parent = new Object;
	Parent->SetName(L"Player");
	Parent->AddComponent(new CTransform);
	Parent->AddComponent(new CCollider2D);
	Parent->AddComponent(new CFlipbookRender);
	Parent->AddComponent(new CPlayerScript);

	Ptr<CStateMachine> pStateMachine = new CStateMachine;
	Parent->AddComponent(pStateMachine.Get());
	pStateMachine->AddState(STATE_TYPE::IDLE, new Idle);
	pStateMachine->AddState(STATE_TYPE::MOVE, new Move);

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

	// 바로 Enter 가 실행되므로 컴포넌트와 플립북을 모두 연결한 뒤에 호출해야 한다
	pStateMachine->ChangeState(STATE_TYPE::IDLE);


	// 2번 오브젝트
	Ptr<Object> Child = new Object;
	Child->SetName(L"SubPlayer");
	Child->AddComponent(new CTransform);
	Child->AddComponent(new CMeshRender);

	Child->Transform()->SetLocalPos(Vec3(500.f, 0.f, 400.f));
	Child->Transform()->SetLocalScale(Vec3(200.f, 200.f, 1.f));

	Child->GetRender()->SetMesh(FIND(AMesh, L"RectMesh"));
	Child->GetRender()->SetMtrl(FIND(AMaterial, L"Std2DMtrl"));

	m_CurLevel->AddObject(0, Parent);
	m_CurLevel->AddObject(0, Child);

	// tilemap object
	Ptr<Object> pTileMap = new Object;
	pTileMap->SetName(L"TileMap");
	pTileMap->AddComponent(new CTransform);
	pTileMap->AddComponent(new CTileRender);

	pTileMap->Transform()->SetLocalPos(Vec3(0.f, -150.f, 500.f));
	Ptr<CTileRender> pTileRender = pTileMap->GetComponent<CTileRender>();
	pTileRender->SetTileMap(FIND(ATileMap, L"\\TileMap\\Stage01.tilemap"));
	/*pTileRender->SetTileCount(4, 4);
	pTileRender->SetTileSize(Vec2(64.f, 64.f));
	Ptr<ASprite> pTileSprite = FIND(ASprite, L"\\Sprite\\TileSprite_0.sprite");

	for (UINT i = 0; i < pTileRender->GetRowCount(); ++i)
	{
		for (UINT j = 0; j < pTileRender->GetColCount(); ++j)
			pTileRender->SetTileSprite(j, i, pTileSprite);
	}*/
	m_CurLevel->AddObject(0, pTileMap);

	Ptr<Object> pMonster = new Object;
	pMonster->SetName(L"Monster");
	pMonster->AddComponent(new CTransform);
	pMonster->AddComponent(new CCollider2D);
	pMonster->AddComponent(new CSpriteRender);
	pMonster->AddComponent(new CMonsterScript);
	pMonster->Transform()->SetLocalPos(Vec3(-250.f, 120.f, 400.f));
	pMonster->Transform()->SetLocalScale(Parent->Transform()->GetLocalScale());
	pMonster->GetRender()->SetMtrl(Parent->GetRender()->GetMtrl());
	pMonster->GetComponent<CSpriteRender>()->SetSprite(FIND(ASprite, L"\\Sprite\\Link_Idle_E_0.sprite"));
	m_CurLevel->AddObject(MONSTER_LAYER, pMonster);

	CollisionMgr::GetInst()->SetLayerCollision(Parent->GetLayerIdx(), pMonster->GetLayerIdx());

	// 레벨 플레이 시작
	m_CurLevel->Begin();
}

static Ptr<Object> FindInHierarchy(const vector<Ptr<Object>>& _Objects,
	const wstring& _Name, vector<Ptr<Object>>* _Result)
{
	for (size_t i = 0; i < _Objects.size(); ++i)
	{
		const Ptr<Object>& pObject = _Objects[i];
		if (pObject->GetName() == _Name)
		{
			if (nullptr == _Result)
				return pObject;

			_Result->push_back(pObject);
		}

		Ptr<Object> pFound = FindInHierarchy(pObject->GetChild(), _Name, _Result);
		if (nullptr != pFound.Get())
			return pFound;
	}

	return nullptr;
}

Ptr<Object> LevelMgr::FindObject(const wstring& _Name) const
{
	if (nullptr == m_CurLevel.Get())
		return nullptr;

	for (UINT i = 0; i < MAX_LAYER; ++i)
	{
		Ptr<Layer> pLayer = m_CurLevel->GetLayer(i);
		Ptr<Object> pFound = FindInHierarchy(pLayer->GetParentObjects(), _Name, nullptr);
		if (nullptr != pFound.Get())
			return pFound;
	}

	return nullptr;
}

void LevelMgr::FindObjects(const wstring& _Name, vector<Ptr<Object>>& _Result) const
{
	_Result.clear();
	if (nullptr == m_CurLevel.Get())
		return;

	for (UINT i = 0; i < MAX_LAYER; ++i)
	{
		Ptr<Layer> pLayer = m_CurLevel->GetLayer(i);
		FindInHierarchy(pLayer->GetParentObjects(), _Name, &_Result);
	}
}

static void CollectLayerObjects(const vector<Ptr<Object>>& _Objects, vector<Ptr<Object>>& _Result)
{
	for (size_t i = 0; i < _Objects.size(); ++i)
	{
		const Ptr<Object>& pObject = _Objects[i];
		if (pObject->IsDead())
			continue;

		_Result.push_back(pObject);
		CollectLayerObjects(pObject->GetChild(), _Result);
	}
}

void LevelMgr::FindObjectsByLayer(UINT _LayerIdx, vector<Ptr<Object>>& _Result) const
{
	_Result.clear();
	if (nullptr == m_CurLevel.Get() || _LayerIdx >= MAX_LAYER)
		return;

	CollectLayerObjects(m_CurLevel->GetLayer(_LayerIdx)->GetParentObjects(), _Result);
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
