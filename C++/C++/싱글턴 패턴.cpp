#include "CGameMgr.h"

// 디자인 패턴 - 설계 유형, 언어에 국한되지 않음
// iterator 패턴 - 데이터를 저장하는 자효구조르 설계할때, 내부 저장요소를 가리키는 iterator 기능을 같이 제공한다. 

// 싱글턴 패턴
// 클래스 (사용자 정의 자료형)
// 자료형으로 객체를 1개만 만들수 있게 제한
// 관리자 (Manager) 역할을 하는 객체를 생성해야 할 때, 해당 클래스를 싱글턴 패턴으로 설계함


int main()
{
	CGameMgr* pMgr = CGameMgr::GetGameMgr();
	
	pMgr = CGameMgr::GetGameMgr();

	CGameMgr::Destory();

	pMgr = CGameMgr::GetGameMgr();

	pMgr = CGameMgr::GetGameMgr();

	CGameMgr::Destory();

	return 0;
}