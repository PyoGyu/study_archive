#pragma once


struct tKeyInfo
{
	KEY_STATE State; // 키 상태
	bool bPressed;	 // 이전 프레임에 눌린적이 있는지 체크

	tKeyInfo() : State(KEY_STATE::NONE), bPressed(false) { }
};

class KeyMgr
{
	SINGLE(KeyMgr);
private:
	vector<tKeyInfo> m_vecKeyInfo;

public:
	void Tick();
	inline KEY_STATE GetKeyState(KEY _Key)	{ return m_vecKeyInfo[(int)_Key].State; }
};


#define CHECK_KEYSTATE(key, state) state == KeyMgr::GetInst()->GetKeyState(key)

#define KEY_RELEASED(key) CHECK_KEYSTATE(key, KEY_STATE::RELEASED)
#define KEY_NONE(key) CHECK_KEYSTATE(key, KEY_STATE::NONE)
#define KEY_DOWN(key) CHECK_KEYSTATE(key, KEY_STATE::DOWN)
#define KEY_PRESSED(key) CHECK_KEYSTATE(key, KEY_STATE::PRESSED)