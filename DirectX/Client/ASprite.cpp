#include "pch.h"
#include "AssetFile.h"
#include "ASprite.h"

ASprite::ASprite()
	: Asset(ASSET_TYPE::SPRITE)
	, m_Offset(0.f, 0.f)
	, m_BackgroundSize(0.f, 0.f)
{}

ASprite::~ASprite()
{}

int ASprite::Save(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, true);
	wstring name = GetName();
	if (!file.Header(*this, name) || !file.Reference(m_Atlas)
		|| !file.Value(m_LeftTop) || !file.Value(m_Slice)
		|| !file.Value(m_Offset) || !file.Value(m_BackgroundSize) || !file.FinishAsset(*this, _RelativePath))
		return E_FAIL;

	SetPath(_RelativePath);
	return S_OK;
}

int ASprite::Load(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, false);
	wstring name;
	Ptr<ATexture> Atlas;
	Vec2 LeftTop, Slice, Offset, BackgroundSize;
	if (!file.Header(*this, name) || !file.Reference(Atlas)
		|| !file.Value(LeftTop) || !file.Value(Slice)
		|| !file.Value(Offset) || !file.Value(BackgroundSize) || !file.Finish())
		return E_FAIL;

	m_Atlas = Atlas;
	m_LeftTop = LeftTop;
	m_Slice = Slice;
	m_Offset = Offset;
	m_BackgroundSize = BackgroundSize;
	file.RestoreGUID(*this);
	SetName(name);
	SetPath(_RelativePath);
	return S_OK;
}

