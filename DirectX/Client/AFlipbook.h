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
    virtual int Save(const wstring& _RelativePath) override;
    virtual int Load(const wstring& _RelativePath) override;

public:
    void AddSprite(Ptr<ASprite> _Sprite);
    void SetSprites(const vector<Ptr<ASprite>>& _vecSprite) { m_vecSprite = _vecSprite; }
    const vector<Ptr<ASprite>>& GetSprites() const { return m_vecSprite; }
    Ptr<ASprite> GetSprite(UINT _Idx) const;
    UINT GetSpriteCount() const { return (UINT)m_vecSprite.size(); }

public:
    AFlipbook();
    virtual ~AFlipbook();
};
