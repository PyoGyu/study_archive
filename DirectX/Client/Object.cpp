#include "pch.h"
#include "Object.h"

#include "LevelMgr.h"
#include "ALevel.h"
#include "Layer.h"
#include "CollisionMgr.h"

Object::Object()
	: m_Parent(nullptr)
	, m_Dead(false)
	, m_LayerIdx(-1)
{
}

Object::~Object()
{
	for (size_t i = 0; i < m_vecCom.size(); ++i)
		m_vecCom[i]->m_Owner = nullptr;

	for (size_t i = 0; i < m_vecScripts.size(); ++i)
		m_vecScripts[i]->m_Owner = nullptr;

	for (size_t i = 0; i < m_vecChild.size(); ++i)
		m_vecChild[i]->m_Parent = nullptr;
}

void Object::MarkDead()
{
	if (m_Dead)
		return;

	m_Dead = true;
	for (size_t i = 0; i < m_vecChild.size(); ++i)
		m_vecChild[i]->MarkDead();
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

	// Child
	for (size_t i = 0; i < m_vecChild.size(); ++i)
	{
		m_vecChild[i]->Begin();
	}
}

void Object::Tick()
{
	if (m_Dead)
		return;

	// script tick
	for (size_t i = 0; i < m_vecScripts.size(); ++i)
	{
		m_vecScripts[i]->Tick();
	}

	// Child
	for (size_t i = 0; i < m_vecChild.size(); ++i)
	{
		m_vecChild[i]->Tick();
	}
}

void Object::FinalTick()
{
	if (m_Dead) 
	{
		// Register dead colliders only to finish existing overlaps before collection.
		for (size_t i = 0; i < m_vecCom.size(); ++i)
		{
			if (m_vecCom[i]->GetType() == COMPONENT_TYPE::COLLIDER2D)
				CollisionMgr::GetInst()->RegisterCollider(m_LayerIdx, static_cast<CCollider2D*>(m_vecCom[i].Get()));
		}

		for (size_t i = 0; i < m_vecChild.size(); ++i)
			m_vecChild[i]->FinalTick();

		return;
	}

	for (size_t i = 0; i < m_vecCom.size(); ++i)
	{
		m_vecCom[i]->FinalTick();
	}

	// Layer 에 등록
	Ptr<ALevel> pCurLevel = LevelMgr::GetInst()->GetCurrentLevel();
	Ptr<Layer> pLayer = pCurLevel->GetLayer(m_LayerIdx);
	pLayer->RegisterObject(this);

	// Child
	for (size_t i = 0; i < m_vecChild.size(); ++i)
	{
		m_vecChild[i]->FinalTick();
	}
}

void Object::Render()
{
	if (m_Dead)
		return;

	// rederinf 기능이 없으면 바로 종료
	if (nullptr == m_Render.Get())
		return;

	// rederinf 컴포넌트에게 렌더링 요청
	m_Render->Render();
}

void Object::AddComponent(Ptr<Component> _Com)
{
	if (_Com->GetType() == COMPONENT_TYPE::TRANSFORM)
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

Ptr<Component> Object::GetComponent(COMPONENT_TYPE _Type) const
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

void Object::AddChild(Ptr<Object> _Object)
{
	if (m_Dead || nullptr == _Object.Get() || _Object->IsDead())
		return;

	for (size_t i = 0; i < m_vecChild.size(); ++i)
	{
		// 이미 자식으로 연결된 오브젝트라면 AddChild 취소
		if (m_vecChild[i] == _Object.Get())
			return;
	}

	// 자식으로 연결
	_Object->m_Parent = this;
	m_vecChild.push_back(_Object.Get());
}

bool Object::IsRender()
{
	if (m_Dead || nullptr == GetRender() || nullptr == GetRender()->GetMesh()
		|| nullptr == GetRender()->GetMtrl() || nullptr == GetRender()->GetMtrl()->GetShader())
	{
		return false;
	}

	return true;
}

bool IsValid(Ptr<Object>& _Object)
{
	if (nullptr == _Object.Get())
		return false;

	if (_Object->IsDead())
	{
		_Object = nullptr;
		return false;
	}

	return true;
}
