#pragma once


struct tKeyInfo
{
	KEY_STATE State; // 키 상태
	bool bPressed;	 // 이전 프레임에 눌린적이 있는지 체크

	tKeyInfo() 
		: State(KEY_STATE::NONE)
		, bPressed(false) 
	{}
};

class KeyMgr
{
	SINGLE(KeyMgr);
private:
	vector<tKeyInfo>	 m_vecKeyInfo;

	Vec2			     m_PrevMousePos;  // 이전 마우스 좌표
	Vec2				 m_MousePos;	  // 마우스 좌표										
	Vec2				 m_MouseDir;	  // 마우스 방향
	// 현재 마우스 좌표에서 이전 마우스 좌표를 배면 방향을 알 수 있음

public:
	void Tick(bool _BlockKeyboard = false);
	inline KEY_STATE GetKeyState(KEY _Key)	{ return m_vecKeyInfo[(int)_Key].State; }
	Vec2 GetMousePos() { return m_MousePos; }
	Vec2 GetMouseDir() { return m_MouseDir; }
};


#define CHECK_KEYSTATE(key, state) state == KeyMgr::GetInst()->GetKeyState(key)

#define KEY_RELEASED(key) CHECK_KEYSTATE(key, KEY_STATE::RELEASED)
#define KEY_NONE(key) CHECK_KEYSTATE(key, KEY_STATE::NONE)
#define KEY_DOWN(key) CHECK_KEYSTATE(key, KEY_STATE::DOWN)
#define KEY_PRESSED(key) CHECK_KEYSTATE(key, KEY_STATE::PRESSED)