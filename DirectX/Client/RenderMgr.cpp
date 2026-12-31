#include "pch.h"
#include "RenderMgr.h"
#include "Device.h"
#include "ImGuiMgr.h"
#include "Object.h"

#include "TimeMgr.h"
#include "AssetMgr.h"
#include <algorithm>

RenderMgr::RenderMgr()
{
}

RenderMgr::~RenderMgr()
{
}

void RenderMgr::Init()
{
	m_DebugObject = new Object;
	m_DebugObject->SetName(L"DebugObject");
	m_DebugObject->AddComponent(new CTransform);
	m_DebugObject->AddComponent(new CMeshRender);
	m_DebugMesh[(UINT)DEBUG_SHAPE::RECT] = FIND(AMesh, L"DebugRectMesh");
	m_DebugMesh[(UINT)DEBUG_SHAPE::CIRCLE] = FIND(AMesh, L"DebugCircleMesh");
	m_DebugObject->GetRender()->SetMtrl(FIND(AMaterial, L"DebugRectMtrl"));
}

void RenderMgr::DrawDebugShape(DEBUG_SHAPE _Shape, const Matrix& _World, const Vec4& _Color, float _Duration)
{
	if ((UINT)_Shape >= (UINT)DEBUG_SHAPE::END || nullptr == m_DebugMesh[(UINT)_Shape].Get())
		return;

	m_vecDebugShape.push_back({ _Shape, _World, _Color, _Duration });
}

void RenderMgr::render_debug()
{
	if (!m_vecCam.empty() && nullptr != m_vecCam[0].Get())
	{
		for (size_t i = 0; i < m_vecDebugShape.size(); ++i)
		{
			tDebugShape& debug = m_vecDebugShape[i];
			m_DebugObject->GetRender()->SetMesh(m_DebugMesh[(UINT)debug.Shape]);
			m_DebugObject->Transform()->SetWorldMat(debug.matWorld);
			m_DebugObject->GetRender()->GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC4_0, &debug.vColor);
			m_DebugObject->Render();
		}
	}

	const float fDT = DT;
	for (tDebugShape& debug : m_vecDebugShape)
		debug.fRemainTime -= fDT;

	m_vecDebugShape.erase(std::remove_if(m_vecDebugShape.begin(), m_vecDebugShape.end(),
		[](const tDebugShape& _Debug)
		{
			return _Debug.fRemainTime <= 0.f;
		}), m_vecDebugShape.end());
}

void RenderMgr::Progress()
{
	//Rendering
	
	// 렌더타겟 클리어
	Device::GetInst()->ClearTarget();

	// 게임 장면은 GameRenderTarget 에 그린다
	Device::GetInst()->SetGameRenderTarget();
	render_player();
	render_debug();

	// SwapChain 렌더타겟으로 변경해서 UI 를 그린다 (게임 장면은 ViewPortUI 에 출력된다)
	Device::GetInst()->SetRenderTarget();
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