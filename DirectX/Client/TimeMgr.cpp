#include "pch.h"
#include "TimeMgr.h"

#include "Engine.h"

TimeMgr::TimeMgr() 
	: m_Frequency{}
	, m_PrevCount{}
	, m_Curcount{}
	, m_DeltaTime(0.f)
	, m_FPS(0)
	, m_AccTime(0.f)
{
	// 현재까지 카운팅한 값
	// ueryPerformanceCounter(); 
	
	// 1초에 카운팅을 몇까지 셀 수 있는지 성능체크                                                                
	QueryPerformanceFrequency(&m_Frequency);

	// 처음 카운팅한 값
	QueryPerformanceCounter(&m_Curcount);
	QueryPerformanceCounter(&m_PrevCount);

	// cpu가 연산
	// GetTickCount64(); // os 가 자체적으로 1초에 1000씩 셈, 시간을 재기에 성능이 너무 떨어짐
}

TimeMgr::~TimeMgr()
{

}

void TimeMgr::Tick()
{
	QueryPerformanceCounter(&m_Curcount);

	m_DeltaTime = (float)(m_Curcount.QuadPart - m_PrevCount.QuadPart) / (float)m_Frequency.QuadPart;

	m_PrevCount = m_Curcount;

	// 시간을 누적해서 1초가 지났는지 확인하는 용도
	m_AccTime += m_DeltaTime;
	
	// TimerMgr 초당 호출횟수 체크 용도
	++m_FPS;

	if (1.f <= m_AccTime)
	{
		wchar_t szString[50] = {};
		swprintf_s(szString, 50, L"FPS : %d, DeltaTime : %f", m_FPS , m_DeltaTime);

		HWND hWnd = Engine::GetInst()->GetMainWnd();
		SetWindowText(hWnd, szString);

		m_FPS = 0;
		m_AccTime = 0.f;
	}	
}
