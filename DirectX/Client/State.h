#pragma once
#include "Entity.h"

// 상태머신이 관리하는 상태 하나의 단위
class State :
    public Entity
{
private:
    class CStateMachine*    m_Owner;    // CStateMachine::AddState 에서 채워진다

public:
    GET(CStateMachine*, Owner);
    class Object* GetOwnerObject() const;

public:
    virtual void Enter() = 0;
    virtual void Tick() = 0;
    virtual void Exit() = 0;

public:
    State();
    virtual ~State();

    friend class CStateMachine;
};
