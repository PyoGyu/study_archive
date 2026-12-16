#include "pch.h"
#include "CCamera.h"

#include "LevelMgr.h"
#include "RenderMgr.h"
#include "Device.h"

CCamera::CCamera()
	: Component(COMPONENT_TYPE::CAMERA)
	,m_Priority(-1)
	,m_ProjType(PROJ_TYPE::ORTHOGRAPHIC)
{
}

CCamera::~CCamera()
{
}


void CCamera::Begin()
{
	// 카메라를 렌더매니저에 등록
	RenderMgr::GetInst()->RegisterCamera(m_Priority, this);
}

void CCamera::FinalTick()
{
	// view 행렬 미리 계산
	Vec3 vWorldPos = GetOwner()->Transform()->GetPos();
	m_matView = XMMatrixTranslation(-vWorldPos.x, -vWorldPos.y, -vWorldPos.z);

	// 투영행렬 계산
	Vec2 vResolution = Device::GetInst()->GetResolution();
	m_matProj = XMMatrixOrthographicLH(vResolution.x, vResolution.y, 1.f, 10000.f);

}

void CCamera::Render()
{
	g_Trans.matView = m_matView;
	g_Trans.matProj = m_matProj;

	Ptr<ALevel> pCurLevel = LevelMgr::GetInst()->GetCurrentLevel();

	pCurLevel->Render();
}
