#include "pch.h"
#include "CTransform.h"

#include "Object.h"
#include "Device.h"
#include "ConstBuffer.h"

CTransform::CTransform() 
	: Component (COMPONENT_TYPE::TRNASFORM) 
	, m_Scale(Vec3(1.f, 1.f, 1.f))
	, m_Dir{}
{
	// 기본 방향값
	m_Dir[(UINT)DIR::RIGHT] = Vec3(1.f, 0.f, 0.f);
	m_Dir[(UINT)DIR::UP]	= Vec3(0.f, 1.f, 0.f);
	m_Dir[(UINT)DIR::FRONT] = Vec3(0.f, 0.f, 1.f);
}

CTransform::~CTransform()
{
}

void CTransform::FinalTick()
{
	// 이동행렬
	Matrix matTrans = XMMatrixTranslation(m_Pos.x, m_Pos.y, m_Pos.z);

	// 크기행렬
	Matrix matScale = XMMatrixScaling(m_Scale.x, m_Scale.y, m_Scale.z);

	// 위치 크기 회전 정보를 월드행렬에 압축해서 월드행렬에 넣어둔다.
	Matrix matRotX = XMMatrixRotationX(m_Rot.x); // XMMatrixRotationX(XM_PI / 6.f)
	Matrix matRotY = XMMatrixRotationY(m_Rot.y);
	Matrix matRotZ = XMMatrixRotationZ(m_Rot.z);

	// 행렬 내부에 오퍼레이터로 연산 들어있음
	Matrix RotMat = matRotX* matRotY* matRotZ;

	// 회전하지 않았을때 기본 상태
	m_Dir[(UINT)DIR::RIGHT] = Vec3(1.f, 0.f, 0.f);
	m_Dir[(UINT)DIR::UP]	= Vec3(0.f, 1.f, 0.f);
	m_Dir[(UINT)DIR::FRONT] = Vec3(0.f, 0.f, 1.f);

	for (int i = 0; i < 3; ++i)
	{
		//XMVector3TransformCoord(m_Dir[i], RotMat); 이건 벡터를 행렬과 크기를 맞출때 3번째가 1이 들어감 = 동차좌표 1
		m_Dir[i] = XMVector3TransformNormal(m_Dir[i], RotMat); // 4번째에 0이 들어감(이동값 무시) = 동차좌표 0
	}

	// 모든 상태정보를 하나로 합쳐둔 월드행렬을 만든다. 
	// 크기 x 자전 x 이동 이 순서로 행렬을 곱해놔야 월드 행렬이 정상 작동함 
	m_matWorld = matScale* RotMat* matTrans;

	// 부모 오브젝트가 있었으며
	if (nullptr != GetOwner()->GetParent())
	{
		const Matrix& matParentWorld = GetOwner()->GetParent()->Transform()->GetWorldMat();
		m_matWorld *= matParentWorld;
	}
}

void CTransform::Binding()
{
	static Ptr<ConstBuffer> pBuffer = Device::GetInst()->GetConstBuffer(CB_TYPE::TRANSFORM);	

	g_Trans.matWorld = m_matWorld;

	pBuffer->SetData(&g_Trans);
	pBuffer->Binding();
}

