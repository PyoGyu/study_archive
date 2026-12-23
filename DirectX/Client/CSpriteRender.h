#pragma once
#include "CRender.h"

#include "ASprite.h"

class CSpriteRender :
    public CRender
{

private:
    Ptr<ASprite>    m_Sprite;

public:
    GET_SET(Ptr<ASprite>, Sprite);

public:
    virtual void Render() override;
    virtual void FinalTick() override;


public:
    CSpriteRender();
    virtual ~CSpriteRender();

};

