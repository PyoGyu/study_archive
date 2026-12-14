#pragma once
#include "Component.h"

class CTransform :
    public Component
{
private:
    Vec3    m_Pos;
    Vec3    m_Rot;
    Vec3    m_Scale;


public:
    GET_SET(Vec3, Pos);
    GET_SET(Vec3, Rot);
    GET_SET(Vec3, Scale);

public:
    void Binding();
    virtual void FinalTick() override;
    void ScaleUpdate(Vec3 _scale);

public:
    CTransform();
    virtual ~CTransform();

};

