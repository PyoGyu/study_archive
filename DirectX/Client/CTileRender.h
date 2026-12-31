#pragma once
#include "CRender.h"
#include "ATileMap.h"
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

    Ptr<ATileMap>           m_TileMap;
    Ptr<StructuredBuffer>   m_TileBuffer;
    vector<tTileData>       m_vecTileData;

    bool UpdateScale();

public:
    GET(Ptr<ATileMap>, TileMap);
    void SetTileMap(Ptr<ATileMap> _TileMap);

public:
    virtual void Begin() override;
    virtual void FinalTick() override;
    virtual void Render() override;

public:
    CTileRender();
    virtual ~CTileRender();
};
