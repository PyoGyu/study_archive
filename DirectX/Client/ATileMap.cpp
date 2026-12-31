#include "pch.h"
#include "AssetFile.h"
#include "ATileMap.h"

ATileMap::ATileMap()
	: Asset(ASSET_TYPE::TILEMAP)
	, m_vecTileSprite(1)
	, m_ColCount(1)
	, m_RowCount(1)
	, m_TileSize(64.f, 64.f)
{}

ATileMap::~ATileMap()
{}

void ATileMap::SetTileCount(UINT _ColCount, UINT _RowCount)
{
	if (0 == _ColCount || 0 == _RowCount || _ColCount > UINT_MAX / _RowCount)
		return;

	if (_ColCount == m_ColCount && _RowCount == m_RowCount)
		return;

	vector<Ptr<ASprite>> vecTileSprite(_ColCount * _RowCount);
	for (UINT i = 0; i < m_RowCount && i < _RowCount; ++i)
	{
		for (UINT j = 0; j < m_ColCount && j < _ColCount; ++j)
			vecTileSprite[i * _ColCount + j] = m_vecTileSprite[i * m_ColCount + j];
	}

	m_vecTileSprite.swap(vecTileSprite);
	m_ColCount = _ColCount;
	m_RowCount = _RowCount;
}

void ATileMap::SetTileSprite(UINT _Col, UINT _Row, Ptr<ASprite> _Sprite)
{
	if (_Col >= m_ColCount || _Row >= m_RowCount)
		return;

	if (nullptr != _Sprite.Get())
	{
		Ptr<ATexture> pAtlas = _Sprite->GetAtlas();
		if (nullptr == pAtlas.Get() || (nullptr != m_Atlas.Get() && m_Atlas != pAtlas))
			return;

		if (nullptr == m_Atlas.Get())
			m_Atlas = pAtlas;
	}

	m_vecTileSprite[_Row * m_ColCount + _Col] = _Sprite;
}

Ptr<ASprite> ATileMap::GetTileSprite(UINT _Col, UINT _Row) const
{
	if (_Col >= m_ColCount || _Row >= m_RowCount)
		return nullptr;

	return m_vecTileSprite[_Row * m_ColCount + _Col];
}

int ATileMap::Save(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, true);
	wstring name = GetName();
	if (!file.Header(*this, name) || !file.Reference(m_Atlas)
		|| !file.Value(m_ColCount) || !file.Value(m_RowCount) || !file.Value(m_TileSize)
		|| !file.References(m_vecTileSprite) || !file.FinishAsset(*this, _RelativePath))
		return E_FAIL;

	SetPath(_RelativePath);
	return S_OK;
}

int ATileMap::Load(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, false);
	wstring name;
	Ptr<ATexture> Atlas;
	UINT ColCount, RowCount;
	Vec2 TileSize;
	vector<Ptr<ASprite>> vecTileSprite;
	if (!file.Header(*this, name) || !file.Reference(Atlas)
		|| !file.Value(ColCount) || !file.Value(RowCount) || !file.Value(TileSize)
		|| !file.References(vecTileSprite) || !file.Finish())
		return E_FAIL;

	if (!ColCount || !RowCount || (UINT64)ColCount * RowCount != vecTileSprite.size())
		return E_FAIL;
	for (const auto& sprite : vecTileSprite)
		if (sprite.Get() && (!Atlas.Get() || sprite->GetAtlas().Get() != Atlas.Get()))
			return E_FAIL;

	m_Atlas = Atlas;
	m_ColCount = ColCount;
	m_RowCount = RowCount;
	m_TileSize = TileSize;
	m_vecTileSprite.swap(vecTileSprite);
	file.RestoreGUID(*this);
	SetName(name);
	SetPath(_RelativePath);
	return S_OK;
}

