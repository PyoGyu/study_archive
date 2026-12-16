#pragma once
#include "CScript.h"

class CCamMoveScript 
    : public CScript
{
public:
    virtual void Tick() override;

public:
    CCamMoveScript();
    virtual ~CCamMoveScript();
};

