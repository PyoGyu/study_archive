#pragma once
#include "EditorUI.h"

// 레벨에 있는 오브젝트들의 목록을 보여주는 UI
class Outliner :
	public EditorUI
{
private:
	virtual void Tick_UI() override;

public:
	Outliner();
	virtual ~Outliner();
};
