#pragma once
#include "Entity.h"

class Component : public Entity
{
private:
	const COMPONENT_TYPE	m_Type;
	class Object*			m_Owner;

public:
	GET(COMPONENT_TYPE, Type);
	GET(Object*, Owner);

public:
	Component(COMPONENT_TYPE _Type);
	virtual ~Component();

	friend class Object;
};

