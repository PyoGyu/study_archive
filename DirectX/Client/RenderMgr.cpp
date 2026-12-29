#include "pch.h"
#include "RenderMgr.h"
#include "Device.h"
#include "ImGuiMgr.h"
#include "Object.h"

RenderMgr::RenderMgr()
{
}

RenderMgr::~RenderMgr()
{
}

void RenderMgr::Init()
{
}

void RenderMgr::Progress()
{
	//Rendering
	
	// 백버퍼 클리어
	Device::GetInst()->ClearTarget();

	render_player();

	// 게임 장면 위에 ImGui 를 그린다
	render_editor();

	// 백버퍼를 프론트 버퍼랑 교체 -> 프론트 버퍼를 화면에 출력
	Device::GetInst()->Present();
}

void RenderMgr::render_player()
{
	for (size_t i = 0; i < m_vecCam.size(); ++i)
	{
		if (nullptr != m_vecCam[i].Get()
			&& (nullptr == m_vecCam[i]->GetOwner() || m_vecCam[i]->GetOwner()->IsDead()))
			m_vecCam[i] = nullptr;
	}

	if (m_vecCam.empty() || nullptr == m_vecCam[0])
		return;

	// Main 카메라로 렌더링
	Ptr<CCamera> pCam = m_vecCam[0];

	pCam->Render();
}

void RenderMgr::render_editor()
{
	ImGuiMgr::GetInst()->Progress();
}

void RenderMgr::RegisterCamera(UINT _Priority, Ptr<CCamera> _Cam)
{
	if (m_vecCam.size() <= _Priority)
	{
		m_vecCam.resize(_Priority + 1);
	}

	m_vecCam[_Priority] = _Cam;


}