#pragma once

// 최상위 관리자(싱글톤 패턴)
// 
class Engine
{
	SINGLE(Engine);
private:
	HWND m_hWnd;

public:
	// 초기화 함수
	int Init(HWND _hWnd, UINT _Width, UINT _Height);

	void ChangWindowResolution(UINT _Width, UINT _Height);
};

