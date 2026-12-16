#include "pch.h"
#include "Object.h"

Object::Object()
{
}

Object::~Object()
{
}

void Object::Begin()
{
	for (size_t i = 0; i < m_vecScripts.size(); ++i)
	{
		m_vecScripts[i]->Begin();
	}

	for (size_t i = 0; i < m_vecCom.size(); ++i)
	{
		m_vecCom[i]->Begin();
	}
}

void Object::Tick()
{
	// script tick
	for (size_t i = 0; i < m_vecScripts.size(); ++i)
	{
		m_vecScripts[i]->Tick();
	}
}

void Object::FinalTick()
{
	for (size_t i = 0; i < m_vecCom.size(); ++i)
	{
		m_vecCom[i]->FinalTick();
	}
}

void Object::Render()
{
	// rederinf 기능이 없으면 바로 종료
	if (nullptr == m_Render.Get())
		return;

	// rederinf 컴포넌트에게 렌더링 요청
	m_Render->Render();
}

void Object::AddComponent(Ptr<Component> _Com)
{
	if (_Com->GetType() == COMPONENT_TYPE::TRNASFORM)
	{
		// Transform 컴포넌트를 보유하고 있지 않아야 한다. (1개만 가질 수 있기 때문에)
		assert(!m_Trans.Get());

		m_Trans = (CTransform*)_Com.Get();
	}
	else if (dynamic_cast<CRender*>(_Com.Get()))
	{
		// 이미 렌더링 관련 컴포넌트를 보유하고 있으면 2번째 입력이기 때문에 문제 발생
		assert(!m_Render.Get());

		m_Render = (CRender*)_Com.Get();

		// 다이나믹 캐스팅 (C++ RTTI)
		//dynamic_cast<CRender*>(_Com.Get());
	}

	else if (_Com->GetType() == COMPONENT_TYPE::SCRIPT)
	{
		_Com->m_Owner = this;
		m_vecScripts.push_back((CScript*)_Com.Get());
		return;
	}

	_Com->m_Owner = this;
	m_vecCom.push_back(_Com);
}

Ptr<Component> Object::GetComponent(COMPONENT_TYPE _Type)
{
	for (UINT i = 0; i < m_vecCom.size(); ++i)
	{
		if (_Type == m_vecCom[i]->GetType())
		{
			return m_vecCom[i];
		}
	}

	return nullptr;
}
