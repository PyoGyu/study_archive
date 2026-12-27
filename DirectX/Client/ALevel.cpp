#include "pch.h"
#include "ALevel.h"

ALevel::ALevel()
	:Asset(ASSET_TYPE::LEVEL)
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i] = new Layer;
		m_Layer[i]->m_LayerIdx = i;
	}
}

ALevel::~ALevel()
{
}

void ALevel::Begin()
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->Begin();
	}
}

void ALevel::Tick()
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->Tick();
	}
}

void ALevel::FinalTick()
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->FinalTick();
	}
}

void ALevel::Render()
{
	for (int i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->Render();
	}
}

void ALevel::AddObject(UINT _LayerIdx, Ptr<Object> _Object)
{
	m_Layer[_LayerIdx]->AddObject(_Object);
}

void ALevel::Deregister()
{
	for (UINT i = 0; i < MAX_LAYER; ++i)
	{
		m_Layer[i]->m_Objects.clear();
	}
}

