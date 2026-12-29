#pragma once
#include "CScript.h"

class CMonsterScript :
    public CScript
{
private:
    float           m_CenterX;
    float           m_MoveSpeed;
    float           m_MoveDir;

public:
    GET_SET(float, MoveSpeed);

    virtual void Begin() override;
    virtual void Tick() override;

public:
    CMonsterScript();
    virtual ~CMonsterScript();
};
