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


//// object의 transform 컴포넌트로부터 현재 위치값을 가져옴
//Vec3 vPos = g_Object->Transform()->GetPos();
//
//// 키입력이 있으면 물체의 위치정보를 수정한다.
//if (KEY_DOWN(KEY::LEFT))
//vPos.x -= 1.f * DT;
//if (KEY_DOWN(KEY::RIGHT))
//vPos.x += 1.f * DT;
//if (KEY_DOWN(KEY::UP))
//vPos.y += 1.f * DT;
//if (KEY_DOWN(KEY::DOWN))
//vPos.y -= 1.f * DT;
//
//// 수정된 위치정보를 다시 오브젝트의 transform 컴포넌트에서 세팅
//g_Object->Transform()->SetPos(vPos);
//
//// 물체를 그린다.
//g_Object->Render();