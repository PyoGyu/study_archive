#pragma once
#include "CScript.h"

#include "State.h"

class CStateMachine :
    public CScript
{
private:
    vector<Ptr<State>>    m_vecState;       // STATE_TYPE 값이 인덱스
    Ptr<State>            m_CurState;
    bool                  m_ChangingState;  // Enter, Exit 실행 중인지

public:
    void AddState(STATE_TYPE _Type, Ptr<State> _State);
    void ChangeState(STATE_TYPE _Type);

public:
    virtual void Tick() override;

public:
    CStateMachine();
    virtual ~CStateMachine();
    
    friend class LevelFile;
};
