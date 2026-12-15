#include "pch.h"
#include "CTransform.h"

#include "Device.h"
#include "ConstBuffer.h"

CTransform::CTransform() 
	: Component (COMPONENT_TYPE::TRNASFORM) 
	, m_Scale(Vec3(1.f, 1.f, 1.f))
{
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

	// 모든 상태정보를 하나로 합쳐둔 월드행렬을 만든다. 
	// 크기 x 자전 x 이동 이 순서로 행렬을 곱해놔야 월드 행렬이 정상 작동함 
	m_matWorild = matScale* RotMat* matTrans;
}

void CTransform::Binding()
{
	static Ptr<ConstBuffer> pBuffer = Device::GetInst()->GetConstBuffer(CB_TYPE::TRANSFORM);	

	tTransform trans = {};

	trans.matWorld = m_matWorild;

	pBuffer->SetData(&trans);
	pBuffer->Binding();
}

