#include "pch.h"
#include "Layer.h"

Layer::Layer()
	:  m_LayerIdx(-1)
{
}

Layer::~Layer()
{
}

void Layer::Begin()
{
	for (size_t i = 0; i < m_ParentObjects.size(); ++i)
	{
		m_ParentObjects[i]->Begin();
	}
}

void Layer::Tick()
{
	for (size_t i = 0; i < m_ParentObjects.size(); ++i)
	{
		m_ParentObjects[i]->Tick();
	}
}

void Layer::FinalTick()
{
	for (size_t i = 0; i < m_ParentObjects.size(); ++i)
	{
		m_ParentObjects[i]->FinalTick();
	}
}

void Layer::Render()
{
	for (size_t i = 0; i < m_ParentObjects.size(); ++i)
	{
		m_ParentObjects[i]->Render();
	}
}

void Layer::AddObject(Ptr<Object> _Object)
{
	// 최상위 부모 포함, 밑에있는 모든 자식을 레벨순회로 전부 접근
	// 넓이우선 탐색 알고리즘
	// queue;
	list<Ptr<Object>> queue;

	queue.push_back(_Object);

	Ptr<Object> pTarget = nullptr;
	while (!queue.empty())
	{
		pTarget = queue.front();
		queue.pop_front();

		pTarget->SetLayerIdx(m_LayerIdx);

		const vector<Ptr<Object>> vecChild = pTarget->GetChild();
		for (size_t i = 0; i < vecChild.size(); ++i)
		{
			queue.push_back(vecChild[i]);
		}
	}

	m_ParentObjects.push_back(_Object);
}

