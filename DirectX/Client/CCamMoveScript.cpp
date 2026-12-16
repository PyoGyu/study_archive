#include "pch.h"
#include "CCamMoveScript.h"

#include "Object.h"

CCamMoveScript::CCamMoveScript()
{
}

CCamMoveScript::~CCamMoveScript()
{
}

void CCamMoveScript::Tick()
{
	Vec3 vPos = Transform()->GetPos();

	if (KEY_DOWN(KEY::UP))
		vPos.y += DT * 2.f;
	if (KEY_DOWN(KEY::DOWN))
		vPos.y -= DT * 2.f;
	if (KEY_DOWN(KEY::LEFT))
		vPos.x -= DT * 2.f;
	if (KEY_DOWN(KEY::RIGHT))
		vPos.x += DT * 2.f;

	Transform()->SetPos(vPos);
}
