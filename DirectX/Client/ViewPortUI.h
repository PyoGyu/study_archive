#pragma once
#include "EditorUI.h"
#include "ATexture.h"

// GameRenderTarget 에 그려진 게임 장면을 출력하는 UI
class ViewPortUI :
	public EditorUI
{
private:
	Ptr<ATexture>	m_GameRenderTarget;

public:
	virtual void Tick_UI() override;

public:
	ViewPortUI();
	virtual ~ViewPortUI();
};
