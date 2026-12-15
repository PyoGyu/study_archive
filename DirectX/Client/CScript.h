#pragma once
#include "Component.h"

#include "KeyMgr.h"
#include "TimeMgr.h"

class CScript :
    public Component
{
private:

public:
    virtual void Tick() = 0;
    virtual void FinalTick() {};

public:
    CScript();
    virtual ~CScript();
};

