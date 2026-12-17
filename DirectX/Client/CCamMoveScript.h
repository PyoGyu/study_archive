#pragma once
#include "CScript.h"

class CCamMoveScript 
    : public CScript
{
private:
    float   m_CamMoveSpeed;

public:
    void Move2D();
    void Move3D();

    GET_SET(float, CamMoveSpeed)

public:
    virtual void Tick() override;

public:
    CCamMoveScript();
    virtual ~CCamMoveScript();
};

