#pragma once
#include "Component.h"

// Object 의 위치정보를 담당하는 컴포넌트
class CTransform :
    public Component
{
private:
    Vec3    m_Pos;
    Vec3    m_Scale;
    Vec3    m_Rot;
    bool    m_IgnoreParentScale; // true 면 부모의 크기에 영향을 받지 않는다

    Vec3    m_LocalDir[3]; // 자기 회전만 반영한 방향
    Vec3    m_WorldDir[3]; // 부모의 회전까지 반영한 방향

    Matrix  m_matWorld; // 오브젝트의 상태정보를 행렬로 만들어둠

public:
    Vec3 GetLocalPos() { return m_Pos; }
    Vec3 GetLocalScale() { return m_Scale; }
    Vec3 GetLocalRot() { return m_Rot; }
    void SetLocalPos(Vec3 _Pos) { m_Pos = _Pos; }
    void SetLocalScale(Vec3 _Scale) { m_Scale = _Scale; }
    void SetLocalRot(Vec3 _Rot) { m_Rot = _Rot; }

    GET_SET(bool, IgnoreParentScale);

    Vec3 GetLocalDir(DIR _Type) const { return m_LocalDir[(UINT)_Type]; }
    Vec3 GetWorldDir(DIR _Type) const { return m_WorldDir[(UINT)_Type]; }
    Vec3 GetDir(DIR _Type) const { return GetLocalDir(_Type); }

    void SetWorldMat(const Matrix& _World) { m_matWorld = _World; }
    const Matrix& GetWorldMat() { return m_matWorld; }

public:
    virtual void FinalTick() override;
    void Binding();

public:
    CTransform();
    virtual ~CTransform();
};
