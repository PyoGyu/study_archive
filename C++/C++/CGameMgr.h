#pragma once

// 실글톤 패턴
class CGameMgr
{
private:
	static CGameMgr* g_pMgr;  // 정적 멤버변수( Data 영역)

public:
	// CGameMgr 를 생성시켜주는 멤버함수 공개
	static CGameMgr* GetGameMgr();

	// CGameMgr 싱글턴 객채를 제거해주는 함수
	static void Destory();


	// 객체 생성을 제한
private:
	CGameMgr();
};