#include "pch.h"
#include "KeyMgr.h"
#include "Engine.h"

int KeyIndex[(int)KEY::KEY_END] = {
	'Q',
	'W',
	'E',
	'R',
	'T',
	'Y',
	'U',
	'I',
	'O',
	'P',
	'A',
	'S',
	'D',
	'F',
	'G',
	'H',
	'J',
	'K',
	'L',
	'Z',
	'X',
	'C',
	'V',
	'B',
	'N',
	'M',
	'1',
	'2',
	'3',
	'4',
	'5',
	'6',
	'7',
	'8',
	'9',
	'0',

	VK_LBUTTON,
	VK_RBUTTON,

	VK_SPACE,
	VK_RETURN,
	VK_ESCAPE,
	VK_LSHIFT,
	VK_LMENU,
	VK_LCONTROL,

	VK_F1,
	VK_F2,
	VK_F3,
	VK_F4,

	VK_INSERT,
	VK_HOME,
	VK_END,

	VK_LEFT,
	VK_RIGHT,
	VK_UP,
	VK_DOWN,
};


KeyMgr::KeyMgr()
{
	m_vecKeyInfo.resize((int)KEY::KEY_END);
}

KeyMgr::~KeyMgr()
{

}

void KeyMgr::Tick(bool _BlockKeyboard)
{
	for (int i = 0; i < (int)KEY::KEY_END; ++i)
	{
		// 키가 눌려있는지 검사
		bool bPressed = (GetAsyncKeyState(KeyIndex[i]) & 0x8001) != 0;
		if (_BlockKeyboard && KeyIndex[i] != VK_LBUTTON && KeyIndex[i] != VK_RBUTTON)
			bPressed = false;

		if (bPressed)
		{
			// 이전에 눌린적이 있다
			if (m_vecKeyInfo[i].bPressed)
			{	
				// 지속적으러 눌려있다
				m_vecKeyInfo[i].State = KEY_STATE::DOWN;
			}
			// 이전에 눌린적이 없다
			else
			{
				// 이번프레임에 막 눌린 상태
				m_vecKeyInfo[i].State = KEY_STATE::PRESSED;
			}

			m_vecKeyInfo[i].bPressed = true;
		}
		// 키가 안 눌렸다.
		else
		{
			// 이전에 눌린적이 없다
			if(m_vecKeyInfo[i].bPressed)
			{
				// 이번프레임에 막 눌린 상태
				m_vecKeyInfo[i].State = KEY_STATE::RELEASED;
			}
			else
			{
				m_vecKeyInfo[i].State = KEY_STATE::NONE;
			}

			m_vecKeyInfo[i].bPressed = false;
		}
	}	

	m_PrevMousePos = m_MousePos;

	// 마우스 좌표정보
	POINT Point = {};
	GetCursorPos(&Point); //윈도우 기준

	ScreenToClient(Engine::GetInst()->GetMainWnd(), &Point);
	m_MousePos = Vec2((float)Point.x, (float)Point.y);

	// 마우스 이동 방향
	m_MouseDir = m_MousePos - m_PrevMousePos;
}
