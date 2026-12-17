#include "pch.h"
#include "CRocketScript.h"

#include "Object.h"

CRocketScript::CRocketScript()
{
}

CRocketScript::~CRocketScript()
{
}

void CRocketScript::Tick()
{
	Vec3 vPos = GetOwner()->Transform()->GetPos();

	vPos.y += DT * 200.f;

	GetOwner()->Transform()->SetPos(vPos);
}
