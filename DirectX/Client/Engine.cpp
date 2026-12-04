#include "pch.h"
#include "Engine.h"

#include "KeyMgr.h"
#include "TimeMgr.h"
#include "Entity.h"
#include "CircleEntity.h"

Engine::Engine() : m_hWnd(nullptr)
{

}

Engine::~Engine()
{
	// DC 삭제 요청
	ReleaseDC(m_hWnd, m_hDC);
}

int Engine::Init(HWND _hWnd, UINT _Width, UINT _Height)
{
	// 에인 윈도우 핸들 저장
	m_hWnd = _hWnd;

	// 윈도우 해상도 요청에
	ChangWindowResolution(_Width, _Height);

	// GPU 를 제어할 수 있는 API인 DirectX11 함수를 이용해서 장치 초기화 진행


	// window GDI DC를 생성 -> cpu 사용하는 방식 
	m_hDC = GetDC(m_hWnd); // 기본펜 검은색, 기본 브러쉬 흰색


	// Test 코드 , Entity 2개 만들어보기
	Entity* pEntity = new Entity;
	pEntity->SetPos(Vec2(800, 450));
	pEntity->SetScale(Vec2(100.f, 100.f));
	m_vecEntity.push_back(pEntity);

	pEntity = new Entity;
	pEntity->SetPos(Vec2(1200, 450));
	pEntity->SetScale(Vec2(50.f, 50.f));
	m_vecEntity.push_back(pEntity);

	CircleEntity* pCEntity = new CircleEntity;
	pCEntity->SetPos(Vec2(500, 200));
	pCEntity->SetScale(Vec2(70.f, 70.f));
	m_vecEntity.push_back(pCEntity);

	return S_OK;
}

void Engine::Progress()
{
	// 관리자 동작 수행
	// 키입력 이벤트 처리 -> KeyMgr
	KeyMgr::GetInst()->Tick();

	// 시간 동기화 -> TimeMgr
	TimeMgr::GetInst()->Tick();

	// 게임객체 동작
	TesTick();

	// 렌더링
	TestRender();
	
}

void Engine::ChangWindowResolution(UINT _Width, UINT _Height)
{
	// 해상도를 조작하려면 메뉴바 유무를 알아야 됨
	bool bMenu = GetMenu(m_hWnd);

	// 실제 렌더링 공간 해상도를 가지기 위한 윈도우의 크기를 알려주는 함수
	RECT rt = { 0, 0, _Width, _Height };

	AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, bMenu);

	// 윈도우 해상도 설정
	// 윈도우 좌상단 기준으로 위치를 설정하고, 가로세로 해상도를 설정할 수 있는 함수
	SetWindowPos(m_hWnd, nullptr, 10, 10, rt.right - rt.left, rt.bottom - rt.top, 0);
}

void Engine::TesTick()
{
	for (UINT i = 0; i < m_vecEntity.size(); ++i)
	{
		m_vecEntity[i]->Tick();
	}

}

void Engine::TestRender()
{
	
	for (UINT i = 0; i < m_vecEntity.size(); ++i)
	{
		m_vecEntity[i]->Render(m_hDC);
	}

}
