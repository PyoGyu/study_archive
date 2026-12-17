#pragma once
#include "Component.h"

class CTransform :
    public Component
{
private:
    Vec3    m_Pos;
    Vec3    m_Rot;
    Vec3    m_Scale;

    Vec3    m_Dir[3];

    Matrix  m_matWorld; // 오브젝트의 상태정보를 행렬로 만들어둠

public:
    GET_SET(Vec3, Pos);
    GET_SET(Vec3, Scale);
    GET_SET(Vec3, Rot);    
    Vec3 GetDir(DIR _Type) { return m_Dir[(UINT)_Type]; }

public:
    void Binding();
    virtual void FinalTick() override;

public:
    CTransform();
    virtual ~CTransform();

};

