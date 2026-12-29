#include "pch.h"
#include "TaskMgr.h"

#include "LevelMgr.h"
#include "TimeMgr.h"

TaskMgr::TaskMgr()
	: m_GarbageTime(0.f)
{}

TaskMgr::~TaskMgr()
{}

void TaskMgr::DeleteObject(Ptr<Object> _Target)
{
	if (nullptr == _Target.Get() || _Target->IsDead() || _Target->GetLayerIdx() < 0)
		return;

	AddTask(TASK_TYPE::DELETE_OBJECT, _Target->GetLayerIdx(), _Target);
}

void TaskMgr::AddTask(TASK_TYPE _Type, UINT _LayerIdx, Ptr<Object> _Target)
{
	Ptr<ALevel> pLevel = LevelMgr::GetInst()->GetCurrentLevel();
	if (nullptr == pLevel.Get() || nullptr == _Target.Get() || _LayerIdx >= MAX_LAYER)
		return;

	tTask task = { _Type, _LayerIdx, _Target, pLevel };
	m_vecTask.push_back(task);
}

void TaskMgr::CollectGarbage()
{
	// Release the previous batch periodically. Other Ptr owners may still exist.
	if (!m_vecGarbage.empty())
	{
		m_GarbageTime += DT;
		if (m_GarbageTime >= 1.f)
		{
			m_vecGarbage.clear();
			m_GarbageTime = 0.f;
		}
	}

	// Only collect objects marked at the end of the previous frame.
	if (nullptr == m_DeadLevel.Get())
		return;

	for (int i = 0; i < MAX_LAYER; ++i)
		m_DeadLevel->GetLayer(i)->CollectDead(m_vecGarbage);

	m_DeadLevel = nullptr;
}

void TaskMgr::Progress()
{
	if (!m_vecProcessing.empty())
		return;

	CollectGarbage();

	if (m_vecTask.empty())
		return;

	// Tasks queued during Begin() belong to the next frame.
	m_vecProcessing.swap(m_vecTask);

	for (size_t i = 0; i < m_vecProcessing.size(); ++i)
	{
		const tTask& task = m_vecProcessing[i];
		if (task.Target->IsDead() || task.Level.Get() != LevelMgr::GetInst()->GetCurrentLevel().Get())
			continue;

		switch (task.Type)
		{
		case TASK_TYPE::CREATE_OBJECT:
			if (task.Target->GetLayerIdx() != -1 || nullptr != task.Target->GetParent().Get())
				break;

			task.Level->AddObject(task.LayerIdx, task.Target);
			task.Target->Begin();
			break;

		case TASK_TYPE::DELETE_OBJECT:
			if (task.Target->GetLayerIdx() < 0)
				break;

			task.Target->MarkDead();
			m_DeadLevel = task.Level;
			break;
		}
	}

	m_vecProcessing.clear();
}
