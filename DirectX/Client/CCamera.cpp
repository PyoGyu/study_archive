#include "pch.h"
#include "CCamera.h"

#include "LevelMgr.h"
#include "RenderMgr.h"
#include "Device.h"
#include "Layer.h"
#include "Object.h"

CCamera::CCamera()
	: Component(COMPONENT_TYPE::CAMERA)
	, m_Priority(-1)
	, m_LayerMask(0xffffffff)
	, m_ProjType(PROJ_TYPE::ORTHOGRAPHIC)
	, m_Width(0.f)
	, m_Height(0.f)
	, m_FOV(XM_PI /2.f)
	, m_Far(10000.f)
	, m_AspectRatio(0.f)
{
	Vec2 Resolution = Device::GetInst()->GetResolution();

	m_Width = Resolution.x;
	m_Height = Resolution.y;
	m_AspectRatio = Resolution.x / Resolution.y;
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
	// view 행렬 계산
	// 카메라의 좌표만큼 물체들에게 빼준다. -> 카메라가 원점일때의 좌표를 알 수 있다. 	
	Vec3 vWorldPos = GetOwner()->Transform()->GetLocalPos();
	Matrix matTrans = XMMatrixTranslation(-vWorldPos.x, -vWorldPos.y, -vWorldPos.z);

	// 카메라가 바라보는 방향을 z축과 평행하게 만든다. 
	// 카메라가 원점에 있고, 바라보는 방향을 z 축이라고 했을때의 물체의 좌표를 알 수 있다. 
	Vec3 vR = GetOwner()->Transform()->GetDir(DIR::RIGHT);
	Vec3 vU = GetOwner()->Transform()->GetDir(DIR::UP);
	Vec3 vF = GetOwner()->Transform()->GetDir(DIR::FRONT);

	Matrix matRot = XMMatrixIdentity();

	matRot._11 = vR.x; matRot._12 = vU.x; matRot._13 = vF.x;
	matRot._21 = vR.y; matRot._22 = vU.y; matRot._23 = vF.y;
	matRot._31 = vR.z; matRot._32 = vU.z; matRot._33 = vF.z;

	// 뷰행렬 == 카메라 원점 이동 -> 카메라 전방방향을 z축으로 돌리는 회전
	m_matView = matTrans * matRot;

	// 게임 화면(ViewPortUI) 크기가 바뀌어도 화면이 찌그러지지 않게, 현재 비율을 사용한다
	Vec2 vResolution = Device::GetInst()->GetGameResolution();
	const float fAspectRatio = vResolution.x / vResolution.y;

	// 투영행렬 계산
	if (PROJ_TYPE::ORTHOGRAPHIC == m_ProjType)
	{
		// 세로 범위는 유지하고, 비율이 달라진 만큼 가로 범위를 조절한다
		m_matProj = XMMatrixOrthographicLH(m_Width * (fAspectRatio / m_AspectRatio), m_Height, 1.f, m_Far);
	}
	// Perspective
	else
	{
		m_matProj = XMMatrixPerspectiveFovLH(m_FOV, fAspectRatio, 1.f, m_Far);
	}	
}

void CCamera::Render()
{
	g_Trans.matView = m_matView;
	g_Trans.matProj = m_matProj;

	// RENDEROM_DOMAIN 에 따른 분류작업
	SortObject();

	// RENDER_DOMAIN 순서대로 렌더링
	for (size_t i = 0; i < m_vecOpaque.size(); ++i)
	{
		m_vecOpaque[i]->Render();
	}

	for (size_t i = 0; i < m_vecMask.size(); ++i)
	{
		m_vecMask[i]->Render();
	}

	for (size_t i = 0; i < m_vecTransparent.size(); ++i)
	{
		m_vecTransparent[i]->Render();
	}
}

void CCamera::VisibleLayer(UINT _LayerIdx, bool _Visible)
{
	if (_LayerIdx >= MAX_LAYER)
		return;

	//1 => 0000 0001 인데 _LayerIdx만큼 <<하니까 만약 index가 2이면 0000 0100 이렇게 사용 가능 
	const UINT bit = 1 << _LayerIdx; 
	if (_Visible)
		m_LayerMask |= bit;
	else
		m_LayerMask &= ~bit;
}

void CCamera::VisivleLayerAll()
{
	m_LayerMask = 0xffffffff;
}

void CCamera::VisibleLayerClear()
{
	m_LayerMask = 0x00000000;
}

void CCamera::SortObject()
{
	m_vecOpaque.clear();
	m_vecMask.clear();
	m_vecTransparent.clear();

	Ptr<ALevel> pCurLevel = LevelMgr::GetInst()->GetCurrentLevel();	
	Ptr<Layer> pLayer = nullptr;

	// 32개의 레이어 반복
	for (UINT i = 0; i < MAX_LAYER; ++i)
	{
		if ((m_LayerMask & (1 << i)) == 0)
			continue;

		pLayer = pCurLevel->GetLayer(i);

		// 각 레이어에 들어있는 오브젝트 확인
		const vector<Ptr<Object>>& vecObject = pLayer->GetObjects();

		for (size_t j = 0; j < vecObject.size(); ++j)
		{
			// 렌더링이 불가능한 오브젝트면 건너뛴다.
			if (false == vecObject[j]->IsRender())
				continue;

			RENDER_DOMAIN domain = vecObject[j]->GetRender()->GetMtrl()->GetDomain();

			switch (domain)
			{
			case RENDER_DOMAIN::DOMAIN_OPAQUE:
				m_vecOpaque.push_back(vecObject[j].Get());
				break;
			case RENDER_DOMAIN::DOMAIN_MASK:
				m_vecMask.push_back(vecObject[j].Get());
				break;
			case RENDER_DOMAIN::DOMAIN_TRANSPARENT:
				m_vecTransparent.push_back(vecObject[j].Get());
				break;
			}
		}
	}
}
