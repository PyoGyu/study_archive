#include "pch.h"
#include "AFlipbook.h"

AFlipbook::AFlipbook()
	: Asset(ASSET_TYPE::FILPBOOK)
{
}

AFlipbook::~AFlipbook()
{
}

Ptr<ASprite> AFlipbook::GetSprite(UINT _Idx) const
{
	if (_Idx >= m_vecSprite.size())
		return nullptr;

	return m_vecSprite[_Idx];
}
