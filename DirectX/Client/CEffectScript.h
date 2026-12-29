#pragma once
#include "CScript.h"

class CEffectScript :
    public CScript
{
public:
    virtual void Begin() override;
    virtual void Tick() override;

public:
    CEffectScript();
    virtual ~CEffectScript();
};
