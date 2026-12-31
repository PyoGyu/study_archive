#include "pch.h"
#include "Engine.h"

#include "Device.h"
#include "KeyMgr.h"
#include "TimeMgr.h"
#include "AssetMgr.h"
#include "LevelMgr.h"
#include "CollisionMgr.h"
#include "TaskMgr.h"
#include "RenderMgr.h"
#include "PathMgr.h"
#include "ImGuiMgr.h"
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
	PathMgr::GetInst()->Init();
	AssetMgr::GetInst()->Init();
	ImGuiMgr::GetInst()->CreateContent();
	LevelMgr::GetInst()->Init();
	RenderMgr::GetInst()->Init();

	if (FAILED(ImGuiMgr::GetInst()->Init()))
	{
		MessageBox(m_hWnd, L"ImGui 초기화 실패", L"엔진 초기화 실패", MB_OK);
		return E_FAIL;
	}

	return S_OK;
}

void Engine::Progress()
{
	// 창이나 ViewPortUI 의 크기가 바뀌었으면, 렌더타겟을 사용하기 전에 다시 만든다
	if (FAILED(Device::GetInst()->ApplyResize()))
	{
		MessageBox(m_hWnd, L"렌더타겟 크기 변경 실패", L"Device 오류", MB_OK);
		DestroyWindow(m_hWnd);
		return;
	}

	// 관리자 동작 수행
	// 키입력 이벤트 처리 -> KeyMgr
	// ImGui 에 입력 중일 때는 게임이 키보드에 반응하지 않게 막는다
	KeyMgr::GetInst()->Tick(ImGuiMgr::GetInst()->IsEditingText());

	// 시간 동기화 -> TimeMgr
	TimeMgr::GetInst()->Tick();

	// 레벨 동작
	if (nullptr != LevelMgr::GetInst()->GetCurrentLevel())
	{
		LevelMgr::GetInst()->Progress();
		CollisionMgr::GetInst()->Progress();

		// 렌더링
		RenderMgr::GetInst()->Progress();
	}	

	TaskMgr::GetInst()->Progress();
}

void Engine::ChangWindowResolution(UINT _Width, UINT _Height)
{
	// Borderless 윈도우는 테두리와 타이틀바가 없으므로, 윈도우 크기가 곧 렌더링 공간 해상도이다
	// 윈도우 해상도 설정
	// 윈도우 좌상단 기준으로 위치를 설정하고, 가로세로 해상도를 설정할 수 있는 함수
	SetWindowPos(m_hWnd, nullptr, 10, 10, _Width, _Height, 0);
}
