#pragma once
#include "Asset.h"

#include "ASprite.h"

// 스프라이트를 재생 순서대로 모아둔 에셋
class AFlipbook :
    public Asset
{
private:
    vector<Ptr<ASprite>>    m_vecSprite;

public:
    void AddSprite(Ptr<ASprite> _Sprite) { m_vecSprite.push_back(_Sprite); }
    Ptr<ASprite> GetSprite(UINT _Idx) const;
    UINT GetSpriteCount() const { return (UINT)m_vecSprite.size(); }

public:
    AFlipbook();
    virtual ~AFlipbook();
};
