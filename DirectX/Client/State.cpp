#include "pch.h"
#include "State.h"

#include "CStateMachine.h"

State::State()
	: m_Owner(nullptr)
{
}

State::~State()
{
}

Object* State::GetOwnerObject() const
{
	return m_Owner->GetOwner();
}
