#include "pch.h"
#include "CStateMachine.h"

CStateMachine::CStateMachine()
	: m_ChangingState(false)
{
}

CStateMachine::~CStateMachine()
{
}

void CStateMachine::AddState(STATE_TYPE _Type, Ptr<State> _State)
{
	assert(_Type < STATE_TYPE::END && _State.Get());

	if (m_vecState.size() <= (size_t)_Type)
		m_vecState.resize((size_t)_Type + 1);

	_State->m_Owner = this;
	m_vecState[(UINT)_Type] = _State;
}

void CStateMachine::ChangeState(STATE_TYPE _Type)
{
	// Enter, Exit 안에서 다시 호출된 전환은 무시한다
	if (m_ChangingState)
		return;

	// 등록하지 않은 상태로 전환하면 여기서 잡는다
	assert((size_t)_Type < m_vecState.size() && m_vecState[(UINT)_Type].Get());

	Ptr<State> pNext = m_vecState[(UINT)_Type];
	if (m_CurState.Get() == pNext.Get())
		return;

	m_ChangingState = true;

	if (nullptr != m_CurState.Get())
		m_CurState->Exit();

	m_CurState = pNext;
	m_CurState->Enter();

	m_ChangingState = false;
}

void CStateMachine::Tick()
{
	if (nullptr != m_CurState.Get())
		m_CurState->Tick();
}
