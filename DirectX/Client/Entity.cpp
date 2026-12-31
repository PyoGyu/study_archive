#include "pch.h"
#include "Entity.h"
#include <objbase.h>
#include <stdexcept>

#pragma comment(lib, "ole32.lib")

UINT Entity::g_NextID = 0;

Entity::Entity()
	: m_GUID{}
	, m_ID(g_NextID++)
	, m_RefCount(0)
{
	if (FAILED(CoCreateGuid(&m_GUID)))
		throw std::runtime_error("Failed to create Entity GUID");
}

Entity::Entity(const Entity& _Other)
	: Entity()
{
	m_Name = _Other.m_Name;
}

Entity::~Entity()
{}

