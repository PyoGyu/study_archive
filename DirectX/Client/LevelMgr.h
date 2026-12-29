#pragma once
#include "ALevel.h"

// 레벨을 관리
class LevelMgr
{
	SINGLE(LevelMgr);
private:
	Ptr<ALevel>		 m_CurLevel;

public:
	Ptr<ALevel> GetCurrentLevel() { return m_CurLevel; }

	void FindObjectsByLayer(UINT _LayerIdx, vector<Ptr<Object>>& _Result) const;
	Ptr<Object> FindObject(const wstring& _Name) const;
	void FindObjects(const wstring& _Name, vector<Ptr<Object>>& _Result) const;

public:
	void Init();
	void Progress(); // 1프레임 진행
	void Render();		
};

