#pragma once
#include "ASprite.h"

class ATileMap :
    public Asset
{
private:
    Ptr<ATexture>           m_Atlas;
    vector<Ptr<ASprite>>    m_vecTileSprite;
    UINT                    m_ColCount;
    UINT                    m_RowCount;
    Vec2                    m_TileSize;

public:
    virtual int Save(const wstring& _RelativePath) override;
    virtual int Load(const wstring& _RelativePath) override;

public:
    GET(Ptr<ATexture>, Atlas);
    GET(UINT, ColCount);
    GET(UINT, RowCount);
    GET_SET(Vec2, TileSize);

    void SetTileCount(UINT _ColCount, UINT _RowCount);
    void SetTileSprite(UINT _Col, UINT _Row, Ptr<ASprite> _Sprite);
    Ptr<ASprite> GetTileSprite(UINT _Col, UINT _Row) const;
    const vector<Ptr<ASprite>>& GetTileSprites() const { return m_vecTileSprite; }

public:
    ATileMap();
    virtual ~ATileMap();
};
