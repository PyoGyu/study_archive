#include "pch.h"
#include "Engine.h"

Engine::Engine() : m_hWnd(nullptr)
{

}

Engine::~Engine()
{

}

int Engine::Init(HWND _hWnd, UINT _Width, UINT _Height)
{
	// 에인 윈도우 핸들 저장
	m_hWnd = _hWnd;

	ChangWindowResolution(_Width, _Height);

	// GPU 를 제어할 수 있는 API인 DirectX11 함수를 이용해서 장치 초기화 진행


	return S_OK;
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
