#include "pch.h"
#include "CTileRender.h"

#include "AssetMgr.h"
#include "Object.h"

CTileRender::CTileRender()
	: CRender(COMPONENT_TYPE::TILE_RENDER)
	, m_TileBuffer(new StructuredBuffer)
	, m_ColCount(0)
	, m_RowCount(0)
	, m_TileSize(64.f, 64.f)
{
	SetMesh(FIND(AMesh, L"RectMesh"));
	SetMtrl(FIND(AMaterial, L"TileMapMtrl"));
	SetTileCount(1, 1);
}

CTileRender::~CTileRender()
{}

void CTileRender::SetTileCount(UINT _ColCount, UINT _RowCount)
{
	if (0 == _ColCount || 0 == _RowCount || _ColCount > UINT_MAX / _RowCount)
		return;

	UINT iTileCount = _ColCount * _RowCount;
	if (_ColCount == m_ColCount && _RowCount == m_RowCount)
		return;

	if (iTileCount != m_ColCount * m_RowCount)
	{
		if (FAILED(m_TileBuffer->Create(sizeof(tTileData), iTileCount)))
			return;
	}

	vector<Ptr<ASprite>> vecTileSprite(iTileCount);
	for (UINT i = 0; i < m_RowCount && i < _RowCount; ++i)
	{
		for (UINT j = 0; j < m_ColCount && j < _ColCount; ++j)
			vecTileSprite[i * _ColCount + j] = m_vecTileSprite[i * m_ColCount + j];
	}

	m_vecTileSprite.swap(vecTileSprite);
	m_vecTileData.resize(iTileCount);
	m_ColCount = _ColCount;
	m_RowCount = _RowCount;

	UpdateScale();
}

void CTileRender::SetTileSize(Vec2 _TileSize)
{
	m_TileSize = _TileSize;
	UpdateScale();
}

void CTileRender::SetTileSprite(UINT _Col, UINT _Row, Ptr<ASprite> _Sprite)
{
	if (_Col >= m_ColCount || _Row >= m_RowCount)
		return;

	m_vecTileSprite[_Row * m_ColCount + _Col] = _Sprite;
}

Ptr<ASprite> CTileRender::GetTileSprite(UINT _Col, UINT _Row) const
{
	if (_Col >= m_ColCount || _Row >= m_RowCount)
		return nullptr;

	return m_vecTileSprite[_Row * m_ColCount + _Col];
}

void CTileRender::UpdateScale()
{
	if (nullptr == GetOwner() || nullptr == GetOwner()->Transform().Get())
		return;

	Ptr<CTransform> pTransform = GetOwner()->Transform();
	Vec3 vScale = pTransform->GetLocalScale();
	vScale.x = m_ColCount * m_TileSize.x;
	vScale.y = m_RowCount * m_TileSize.y;
	pTransform->SetLocalScale(vScale);
}

void CTileRender::Begin()
{
	UpdateScale();
}

void CTileRender::FinalTick()
{}

void CTileRender::Render()
{
	Ptr<ASprite> pAtlasSprite = nullptr;
	Vec2 vTexel(0.f, 0.f);

	for (size_t i = 0; i < m_vecTileSprite.size(); ++i)
	{
		const Ptr<ASprite>& pSprite = m_vecTileSprite[i];
		tTileData& data = m_vecTileData[i];
		if (nullptr == pSprite.Get() || nullptr == pSprite->GetAtlas().Get())
		{
			data = {};
			continue;
		}

		if (nullptr == pAtlasSprite.Get())
		{
			pAtlasSprite = pSprite;
			Ptr<ATexture> pAtlas = pSprite->GetAtlas();
			if (pAtlas->GetWidth() <= 0.f || pAtlas->GetHeight() <= 0.f)
				return;

			vTexel = Vec2(1.f / pAtlas->GetWidth(), 1.f / pAtlas->GetHeight());
		}

		data.vLeftTopUV = pSprite->GetLeftTop() * vTexel;
		data.vSliceUV = pSprite->GetSlice() * vTexel;
	}

	if (nullptr == pAtlasSprite.Get())
		return;

	int iColCount = (int)m_ColCount;
	int iRowCount = (int)m_RowCount;
	GetMtrl()->SetScalarParam(SCALAR_PARAM::INT_0, &iColCount);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::INT_1, &iRowCount);

	if (FAILED(m_TileBuffer->SetData(m_vecTileData.data(), (UINT)m_vecTileData.size())))
		return;

	m_TileBuffer->Binding(8);
	RenderSprite(pAtlasSprite);
	m_TileBuffer->Clear(8);
}
