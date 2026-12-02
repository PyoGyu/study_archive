#include "CGameMgr.h"

CGameMgr* CGameMgr::g_pMgr = nullptr;

CGameMgr::CGameMgr()
{

}

CGameMgr* CGameMgr::GetGameMgr()
{
	// GetGameMgr 함수가 종료되도 객체가 사라지지 않아야 하기 때문에
	// 동적할당을 해서 힙 공간에 생성시키고 그 주소를 반환한다.
	if (nullptr == g_pMgr)
	{
		g_pMgr = new CGameMgr;
	}

	return g_pMgr;
}

// CGameMgr 싱글턴 객채를 제거해주는 함수
void CGameMgr::Destory() 
{
	if (nullptr != g_pMgr)
	{
		delete g_pMgr;
		g_pMgr = nullptr;
	}
}
