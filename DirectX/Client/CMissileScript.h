#pragma once
#include "CScript.h"

class CMissileScript :
    public CScript
{
private:
    Ptr<Object>     m_Target;
    Vec3            m_MoveDir;
    Vec3            m_TargetDir;
    float           m_Speed;
    float           m_TurnSpeed;
    float           m_Life;
    float           m_ElapsedTime;
    float           m_DetectRange;
    float           m_SearchInterval;
    float           m_SearchTime;

    void FindTarget();
    bool TurnToTarget();
    void Explode();

public:
    GET_SET(float, TurnSpeed);
    GET_SET(float, Life);
    GET_SET(float, DetectRange);
    GET_SET(float, SearchInterval);

    virtual void Tick() override;

public:
    CMissileScript();
    virtual ~CMissileScript();
};

