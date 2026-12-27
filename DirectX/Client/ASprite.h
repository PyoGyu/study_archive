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
    Vec2            m_Offset; // Sprite +x right, +y up
    Vec2            m_BackgroundSize;
    
public:
    GET_SET(Ptr<ATexture>, Atlas);
    GET_SET(Vec2, LeftTop);
    GET_SET(Vec2, Slice);
    GET_SET(Vec2, Offset);
    GET_SET(Vec2, BackgroundSize);

public:
    ASprite();
    virtual ~ASprite();

};

