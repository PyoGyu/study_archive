#pragma once
#include "Component.h"

class CTransform :
    public Component
{
private:
    Vec3    m_Pos;
    Vec3    m_Rot;
    Vec3    m_Scale;

    bool    m_IgnoreParentScale; // true 면 부모의 크기에 영향을 받지 않는다

    Vec3    m_Dir[3];

    Matrix  m_matWorld; // 오브젝트의 상태정보를 행렬로 만들어둠

public: 
    Vec3 GetLocalPos() { return m_Pos; }
    Vec3 GetLocalScale() { return m_Scale; }
    Vec3 GetLocalRot() { return m_Rot; }
    void SetLocalPos(Vec3 _Pos) { m_Pos = _Pos; }
    void SetLocalScale(Vec3 _Scale) { m_Scale = _Scale; }
    void SetLocalRot(Vec3 _Rot) { m_Rot = _Rot; }

    GET_SET(bool, IgnoreParentScale);

    Vec3 GetDir(DIR _Type) { return m_Dir[(UINT)_Type]; }

    const Matrix& GetWorldMat() { return m_matWorld; }

public:
    void Binding();
    virtual void FinalTick() override;

public:
    CTransform();
    virtual ~CTransform();

};

