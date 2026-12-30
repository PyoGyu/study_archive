#pragma once
#include "CRender.h"
#include "ASprite.h"
#include "StructuredBuffer.h"

class CTileRender :
    public CRender
{
private:
    struct tTileData
    {
        Vec2 vLeftTopUV;
        Vec2 vSliceUV;
    };

    Ptr<StructuredBuffer>   m_TileBuffer;
    vector<Ptr<ASprite>>    m_vecTileSprite;
    vector<tTileData>       m_vecTileData;
    UINT                    m_ColCount;
    UINT                    m_RowCount;
    Vec2                    m_TileSize;

    void UpdateScale();

public:
    GET(UINT, ColCount);
    GET(UINT, RowCount);
    GET(Vec2, TileSize);

    void SetTileCount(UINT _ColCount, UINT _RowCount);
    void SetTileSize(Vec2 _TileSize);
    void SetTileSprite(UINT _Col, UINT _Row, Ptr<ASprite> _Sprite);
    Ptr<ASprite> GetTileSprite(UINT _Col, UINT _Row) const;

public:
    virtual void Begin() override;
    virtual void FinalTick() override;
    virtual void Render() override;

public:
    CTileRender();
    virtual ~CTileRender();
};
