#pragma once

// 최상위 관리자(싱글톤 패턴)
// 

class Entity;

class Engine
{
	SINGLE(Engine);
private:
	HWND m_hWnd;

public:
	// 초기화 함수
	int Init(HWND _hWnd, UINT _Width, UINT _Height);

	 // 매 프레임 동작 실행
	void Progress();

	void ChangWindowResolution(UINT _Width, UINT _Height);

private:
	void TesTick();
	void TestRender();

public:
	HWND GetMainWnd() { return m_hWnd; }
};


/*
class Engine
{
	SINGLE(Engine);
private:
	HWND m_hWnd;
	vector<Entity*> m_vecEntity;

	// 그림도구 가방
	HDC m_hDC;

public:
	// 초기화 함수
	int Init(HWND _hWnd, UINT _Width, UINT _Height);

	void Progress();

	void ChangWindowResolution(UINT _Width, UINT _Height);

private:
	void TesTick();
	void TestRender();

public:
	HWND GetMainWnd() { return m_hWnd; }
};
*/