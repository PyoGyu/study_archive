#include "pch.h"
#include "CircleEntity.h"

#include "KeyMgr.h"
#include "TimeMgr.h"

//void CircleEntity::Tick()
//{
//	Vec2 pos = GetPos();
//
//	if (KEY_DOWN(KEY::W))
//	{
//		SetPos(pos) = pos.y - DT * 100.f;
//	}
//
//	if (KEY_DOWN(KEY::S))
//	{
//		SetPos(pos) = pos.y + DT * 100.f;
//	}
//
//	if (KEY_DOWN(KEY::A))
//	{
//		SetPos(pos) = pos.x - DT * 100.f;
//	}
//
//	if (KEY_DOWN(KEY::D))
//	{
//		SetPos(pos) = pos.x + DT * 100.f;
//	}
//}

void CircleEntity::Render(HDC _dc)
{
	/*Vec2 pos = GetPos();
	Vec2 scale = GetScale();
	Ellipse(_dc, pos.x - scale.x / 2.f, pos.y - scale.y / 2.f
		, pos.x + scale.x / 2.f
		, pos.y + scale.y / 2.f);*/
}


CircleEntity::CircleEntity()
{

}

CircleEntity::~CircleEntity()
{

}