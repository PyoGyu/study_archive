#include "pch.h"
#include "ASprite.h"

ASprite::ASprite()
	: Asset(ASSET_TYPE::SPRITE)
	, m_Offset(0.f, 0.f)
	, m_BackgroundSize(0.f, 0.f)
{
}

ASprite::~ASprite()
{
}
