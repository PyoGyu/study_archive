#include "pch.h"
#include "Entity.h"

#include "TimeMgr.h"
#include "KeyMgr.h"


Entity::Entity() : m_RefCount(0)
{
}

Entity::~Entity()
{
}














/*
void Entity::Tick()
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

void Entity::Render(HDC _dc)
{
	// 그림을 그릴 목적지 -> 윈도우
	// 
	Rectangle(_dc, m_Pos.x - m_Scale.x / 2.f, m_Pos.y - m_Scale.y / 2.f
		, m_Pos.x + m_Scale.x / 2.f
		, m_Pos.y + m_Scale.y / 2.f);
}

*/