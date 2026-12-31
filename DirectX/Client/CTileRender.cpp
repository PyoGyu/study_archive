#include "pch.h"
#include "CTileRender.h"

#include "AssetMgr.h"
#include "Object.h"

CTileRender::CTileRender()
	: CRender(COMPONENT_TYPE::TILE_RENDER)
	, m_TileBuffer(new StructuredBuffer)
{
	SetMesh(FIND(AMesh, L"RectMesh"));
	SetMtrl(FIND(AMaterial, L"TileMapMtrl"));
}

CTileRender::~CTileRender()
{}

void CTileRender::SetTileMap(Ptr<ATileMap> _TileMap)
{
	m_TileMap = _TileMap;
	UpdateScale();
}

bool CTileRender::UpdateScale()
{
	if (nullptr == m_TileMap.Get() || nullptr == GetOwner() || nullptr == GetOwner()->Transform().Get())
		return false;

	Ptr<CTransform> pTransform = GetOwner()->Transform();
	Vec3 vScale = pTransform->GetLocalScale();
	Vec2 vTileSize = m_TileMap->GetTileSize();
	float fWidth = m_TileMap->GetColCount() * vTileSize.x;
	float fHeight = m_TileMap->GetRowCount() * vTileSize.y;
	if (vScale.x == fWidth && vScale.y == fHeight)
		return false;

	pTransform->SetLocalScale(Vec3(fWidth, fHeight, vScale.z));
	return true;
}

void CTileRender::Begin()
{
	UpdateScale();
}

void CTileRender::FinalTick()
{
	if (UpdateScale())
		GetOwner()->Transform()->FinalTick();
}

void CTileRender::Render()
{
	if (nullptr == m_TileMap.Get())
		return;

	Ptr<ATexture> pAtlas = m_TileMap->GetAtlas();
	if (nullptr == pAtlas.Get() || pAtlas->GetWidth() <= 0.f || pAtlas->GetHeight() <= 0.f)
		return;

	const vector<Ptr<ASprite>>& vecSprite = m_TileMap->GetTileSprites();
	UINT iTileCount = (UINT)vecSprite.size();
	if (m_vecTileData.size() != iTileCount)
	{
		if (FAILED(m_TileBuffer->Create(sizeof(tTileData), iTileCount)))
			return;

		m_vecTileData.resize(iTileCount);
	}

	Vec2 vTexel(1.f / pAtlas->GetWidth(), 1.f / pAtlas->GetHeight());
	for (UINT i = 0; i < iTileCount; ++i)
	{
		const Ptr<ASprite>& pSprite = vecSprite[i];
		tTileData& data = m_vecTileData[i];
		if (nullptr == pSprite.Get())
		{
			data = {};
			continue;
		}

		data.vLeftTopUV = pSprite->GetLeftTop() * vTexel;
		data.vSliceUV = pSprite->GetSlice() * vTexel;
	}

	if (FAILED(m_TileBuffer->SetData(m_vecTileData.data(), iTileCount)))
		return;

	GetOwner()->Transform()->Binding();

	int iColCount = (int)m_TileMap->GetColCount();
	int iRowCount = (int)m_TileMap->GetRowCount();
	GetMtrl()->SetScalarParam(SCALAR_PARAM::INT_0, &iColCount);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::INT_1, &iRowCount);
	GetMtrl()->SetTexture(TEX_PARAM::TEX_0, pAtlas);
	GetMtrl()->Binding();

	m_TileBuffer->Binding(8);
	GetMesh()->Render();
	m_TileBuffer->Clear(8);
}
