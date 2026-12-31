#pragma once
#include "EditorUI.h"

// 메인 윈도우 상단의 메뉴바
class MenuUI :
	public EditorUI
{
public:
	virtual void Tick() override;
	virtual void Tick_UI() override;

public:
	MenuUI();
	virtual ~MenuUI();
};
