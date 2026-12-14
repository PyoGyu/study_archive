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

void CTransform::Binding()
{
	static Ptr<ConstBuffer> pBuffer = Device::GetInst()->GetConstBuffer(CB_TYPE::TRANSFORM);
	pBuffer->SetData(&m_Pos, sizeof(Vec3));
	pBuffer->Binding();
}

void CTransform::FinalTick()
{
}

void CTransform::ScaleUpdate(Vec3 _scale)
{
	SetScale(_scale);

	m_Pos.x *= _scale.x;
	m_Pos.y *= _scale.y;
	m_Pos.z *= _scale.z;

	SetPos(m_Pos);
	Device::GetInst()->GetConstBuffer(CB_TYPE::TRANSFORM)->SetData(&m_Pos, sizeof(Vec3));
	Device::GetInst()->GetConstBuffer(CB_TYPE::TRANSFORM)->Binding();
}
