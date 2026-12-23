#pragma once
#include "Asset.h"

#include "ATexture.h"

class ASprite :
    public Asset
{
private:
    Ptr<ATexture>   m_Atlas;
    Vec2            m_LeftTop;
    Vec2            m_Slice;

public:
    GET_SET(Ptr<ATexture>, Atlas);
    GET_SET(Vec2, LeftTop);
    GET_SET(Vec2, Slice);

public:
    ASprite();
    virtual ~ASprite();

};

