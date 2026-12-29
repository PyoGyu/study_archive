#include "pch.h"
#include "CEffectScript.h"

#include "Object.h"
#include "TaskMgr.h"

CEffectScript::CEffectScript()
{}

CEffectScript::~CEffectScript()
{}

void CEffectScript::Begin()
{
	Ptr<CFlipbookRender> pRender = GetOwner()->GetComponent<CFlipbookRender>();
	if (nullptr != pRender.Get())
		pRender->Play(0, 30.f, false);
}

void CEffectScript::Tick()
{
	Ptr<CFlipbookRender> pRender = GetOwner()->GetComponent<CFlipbookRender>();
	if (nullptr == pRender.Get() || !pRender->GetPlaying())
		TaskMgr::GetInst()->DeleteObject(GetOwner());
}
