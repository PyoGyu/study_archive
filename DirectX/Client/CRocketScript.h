#pragma once
#include "CScript.h"

class CRocketScript :
    public CScript
{
private:
    virtual void Tick() override;

public:
    CRocketScript();
    virtual ~CRocketScript();
};

