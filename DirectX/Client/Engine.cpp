#include "pch.h"
#include "Engine.h"

#include "Device.h"
#include "KeyMgr.h"
#include "TimeMgr.h"
#include "AssetMgr.h"
#include "LevelMgr.h"
#include "Entity.h"

Engine::Engine() 
	: m_hWnd(nullptr)
{
}

Engine::~Engine()
{
}

int Engine::Init(HWND _hWnd, UINT _Width, UINT _Height)
{
	// 에인 윈도우 핸들 저장
	m_hWnd = _hWnd;

	// 윈도우 해상도 요청에
	ChangWindowResolution(_Width, _Height);

	// GPU 를 제어할 수 있는 API인 DirectX11 함수를 이용해서 장치 초기화 진행
	if (FAILED(Device::GetInst()->Init(m_hWnd, _Width, _Height, true)))
	{
		MessageBox(m_hWnd, L"Device 초기화 실패", L"엔진 초기화 실패", MB_OK);
		return E_FAIL;
	}

	// Manager 초기화
	AssetMgr::GetInst()->Init();
	LevelMgr::GetInst()->Init();

	return S_OK;
}

void Engine::Progress()
{
	// 관리자 동작 수행
	// 키입력 이벤트 처리 -> KeyMgr
	KeyMgr::GetInst()->Tick();

	// 시간 동기화 -> TimeMgr
	TimeMgr::GetInst()->Tick();

	// 레벨 동작
	LevelMgr::GetInst()->Progress();


	// ====================
	// Rendering
	// ====================
	// 백버퍼 클리어
	Device::GetInst()->ClearTarget();

	// 백버퍼에 물체 렌더링
	LevelMgr::GetInst()->Render();

	// 백버퍼를 프론트 버퍼랑 교체 -> 프론트 버퍼를 화면에 출력
	Device::GetInst()->Present();
	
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
