#pragma once

class TimeMgr
{
	SINGLE(TimeMgr);
private:
	LARGE_INTEGER	m_Frequency;	// 1초당 셀 수 있는 카운트
	LARGE_INTEGER	m_PrevCount;	// 이전 프레임 카운팅
	LARGE_INTEGER	m_Curcount;		// 이번 프레임 카운팅
	float			m_DeltaTime;	// 1프레임 실행 시간
	LONGLONG		m_FPS;
	float			m_AccTime;		// 시간 누적용

public:
	void Tick();
	float GetDelataTime() { return m_DeltaTime; }
};

#define DT	TimeMgr::GetInst()->GetDelataTime()