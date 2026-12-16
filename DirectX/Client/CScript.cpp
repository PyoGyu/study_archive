#include "pch.h"
#include "CScript.h"

#include "Object.h"


CScript::CScript()
	:Component(COMPONENT_TYPE::SCRIPT)
{
}

CScript::~CScript()
{
}

CTransform* CScript::Transform()
{
	return GetOwner()->Transform().Get();
}