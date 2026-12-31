#include "pch.h"
#include "AssetFile.h"
#include "AFlipbook.h"

AFlipbook::AFlipbook()
	: Asset(ASSET_TYPE::FLIPBOOK)
{
}

AFlipbook::~AFlipbook()
{
}

void AFlipbook::AddSprite(Ptr<ASprite> _Sprite)
{
	if (nullptr != _Sprite.Get())
		m_vecSprite.push_back(_Sprite);
}

Ptr<ASprite> AFlipbook::GetSprite(UINT _Idx) const
{
	if (_Idx >= GetSpriteCount())
		return nullptr;

	return m_vecSprite[_Idx];
}

int AFlipbook::Save(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, true);
	wstring name = GetName();
	if (!file.Header(*this, name) || !file.References(m_vecSprite) || !file.FinishAsset(*this, _RelativePath))
		return E_FAIL;

	SetPath(_RelativePath);
	return S_OK;
}

int AFlipbook::Load(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, false);
	wstring name;
	vector<Ptr<ASprite>> vecSprite;
	if (!file.Header(*this, name) || !file.References(vecSprite) || !file.Finish())
		return E_FAIL;

	m_vecSprite.swap(vecSprite);
	file.RestoreGUID(*this);
	SetName(name);
	SetPath(_RelativePath);
	return S_OK;
}

