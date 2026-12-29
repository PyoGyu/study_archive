#pragma once
#include "ALevel.h"

struct tTask
{
	TASK_TYPE		Type;
	UINT			LayerIdx;
	Ptr<Object>		Target;
	Ptr<ALevel>		Level;
};

class TaskMgr
{
	SINGLE(TaskMgr);
private:
	vector<tTask>	m_vecTask;
	vector<tTask>	m_vecProcessing;

	Ptr<ALevel>		m_DeadLevel;
	vector<Ptr<Object>>	m_vecGarbage;
	float			m_GarbageTime;

private:
	void CollectGarbage();

public:
	void DeleteObject(Ptr<Object> _Target);
	void AddTask(TASK_TYPE _Type, UINT _LayerIdx, Ptr<Object> _Target);
	void Progress();
};
