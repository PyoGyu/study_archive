#include "pch.h"
#include "CSpriteRender.h"

#include "AssetMgr.h"
#include "CTransform.h"

CSpriteRender::CSpriteRender()
	: CRender(COMPONENT_TYPE::SPRITE_RENDER)
{
	SetMesh(FIND(AMesh, L"RectMesh"));
	SetMtrl(FIND(AMaterial, L"Sprite2DMtrl"));
}

CSpriteRender::~CSpriteRender()
{
}

void CSpriteRender::FinalTick()
{
}

void CSpriteRender::Render()
{	
	RenderSprite(m_Sprite);
}