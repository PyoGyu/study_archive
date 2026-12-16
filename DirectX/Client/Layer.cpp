#include "pch.h"
#include "Layer.h"

Layer::Layer()
{
}

Layer::~Layer()
{
}


void Layer::Begin()
{
	for (size_t i = 0; i < m_Objects.size(); ++i)
	{
		m_Objects[i]->Begin();
	}
}

void Layer::Tick()
{
	for (size_t i = 0; i < m_Objects.size(); ++i)
	{
		m_Objects[i]->Tick();
	}
}

void Layer::FinalTick()
{
	for (size_t i = 0; i < m_Objects.size(); ++i)
	{
		m_Objects[i]->FinalTick();
	}
}

void Layer::Render()
{
	for (size_t i = 0; i < m_Objects.size(); ++i)
	{
		m_Objects[i]->Render();
	}
}

