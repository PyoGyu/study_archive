#pragma once
#include "CScript.h"

class CPlayerScript :
    public CScript
{
private:

public:
    virtual void Tick() override;

public:
    CPlayerScript();
    virtual ~CPlayerScript();
};

