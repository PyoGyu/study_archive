#include "pch.h"
#include "ViewPortUI.h"

#include "AssetMgr.h"
#include "Device.h"

ViewPortUI::ViewPortUI()
	: EditorUI("ViewPort")
	, m_GameRenderTarget(FIND(ATexture, L"GameRenderTarget"))
{
}

ViewPortUI::~ViewPortUI()
{
}

void ViewPortUI::Tick_UI()
{
	const ImVec2 vSize = ImGui::GetContentRegionAvail();
	if (nullptr == m_GameRenderTarget.Get() || vSize.x < 1.f || vSize.y < 1.f)
		return;

	// 게임 해상도를 이 창의 크기에 맞추도록 요청한다 (다음 프레임에 적용)
	const UINT Width = (UINT)vSize.x;
	const UINT Height = (UINT)vSize.y;
	if (Width != (UINT)m_GameRenderTarget->GetWidth() || Height != (UINT)m_GameRenderTarget->GetHeight())
		Device::GetInst()->RequestGameResize(Width, Height);

	ImGui::Image((ImTextureID)m_GameRenderTarget->GetSRV().Get(), ImVec2((float)Width, (float)Height));
}
