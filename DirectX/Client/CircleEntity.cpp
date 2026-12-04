#include "pch.h"
#include "CircleEntity.h"

#include "KeyMgr.h"
#include "TimeMgr.h"

void CircleEntity::Tick()
{
	if (KEY_DOWN(KEY::W))
	{
		m_Pos.y -= DT * 100.f;
	}

	if (KEY_DOWN(KEY::S))
	{
		m_Pos.y += DT * 100.f;
	}

	if (KEY_DOWN(KEY::A))
	{
		m_Pos.x -= DT * 100.f;
	}

	if (KEY_DOWN(KEY::D))
	{
		m_Pos.x += DT * 100.f;
	}
}

void CircleEntity::Render(HDC _dc)
{
	Ellipse(_dc, m_Pos.x - m_Scale.x / 2.f, m_Pos.y - m_Scale.y / 2.f
		, m_Pos.x + m_Scale.x / 2.f
		, m_Pos.y + m_Scale.y / 2.f);
}


CircleEntity::CircleEntity()
	: m_RefCount(0)
{

}

CircleEntity::~CircleEntity()
{

}