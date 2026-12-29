#include "pch.h"
#include "CTransform.h"

#include "Object.h"
#include "Device.h"
#include "ConstBuffer.h"

CTransform::CTransform()
	: Component(COMPONENT_TYPE::TRANSFORM)
	, m_Scale(Vec3(1.f, 1.f, 1.f))
	, m_IgnoreParentScale(false)
	, m_LocalDir{}
	, m_WorldDir{}
{
	// 기본 방향값
	m_LocalDir[(UINT)DIR::RIGHT] = Vec3(1.f, 0.f, 0.f);
	m_LocalDir[(UINT)DIR::UP]    = Vec3(0.f, 1.f, 0.f);
	m_LocalDir[(UINT)DIR::FRONT] = Vec3(0.f, 0.f, 1.f);

	for (int i = 0; i < 3; ++i)
		m_WorldDir[i] = m_LocalDir[i];
}

CTransform::~CTransform()
{
}

static Matrix GetRotationMatrix(const Vec3& _Rot)
{
	return XMMatrixRotationX(_Rot.x) * XMMatrixRotationY(_Rot.y) * XMMatrixRotationZ(_Rot.z);
}

// 부모의 월드행렬에서 크기를 제거한 행렬을 구한다
static Matrix GetParentWithoutScale(Object* _Parent, const Matrix& _ParentRotation)
{
	const Matrix& matWorld = _Parent->Transform()->GetWorldMat();
	XMVECTOR vScale, vRot, vPos;

	// 음수 크기의 부호는 월드행렬에서 정확히 복원할 수 없으므로, 조상의 크기를 직접 확인한다
	bool bPositiveScale = true;
	for (Object* pObj = _Parent; pObj; pObj = pObj->GetParent().Get())
	{
		Vec3 vLocalScale = pObj->Transform()->GetLocalScale();
		if (vLocalScale.x <= 0.f || vLocalScale.y <= 0.f || vLocalScale.z <= 0.f)
		{
			bPositiveScale = false;
			break;
		}
	}

	// 크기의 역행렬을 부모 월드행렬 앞에 곱해서 부모의 크기를 상쇄시킨다
	if (bPositiveScale && XMMatrixDecompose(&vScale, &vRot, &vPos, matWorld)
		&& XMVector3Greater(vScale, XMVectorReplicate(0.000001f)))
	{
		Matrix matScale = XMMatrixScalingFromVector(vScale);
		Matrix matInvScale = XMMatrixInverse(nullptr, matScale);
		return matInvScale * matWorld;
	}

	// 크기가 0 이거나, 반전되거나, 찌그러진 행렬은 분해할 수 없으므로 부모의 회전과 위치만 사용한다
	Matrix matParent = _ParentRotation;

	matParent.Translation(matWorld.Translation());
	return matParent;
}

void CTransform::FinalTick()
{
	// 이동 행렬
	Matrix matTrans = XMMatrixTranslation(m_Pos.x, m_Pos.y, m_Pos.z);

	// 크기 행렬
	Matrix matScale = XMMatrixScaling(m_Scale.x, m_Scale.y, m_Scale.z);

	// 위치 크기 회전 정보를 월드행렬에 압축해서 월드행렬에 넣어둔다.
	// 크기 x 자전 x 이동 이 순서로 행렬을 곱해놔야 월드 행렬이 정상 작동함
	Matrix matRot = GetRotationMatrix(m_Rot);
	m_matWorld = matScale * matRot * matTrans;

	// 회전행렬의 각 행이 +X, +Y, +Z 축의 방향이다
	m_LocalDir[(UINT)DIR::RIGHT] = matRot.Right();
	m_LocalDir[(UINT)DIR::UP]    = matRot.Up();
	m_LocalDir[(UINT)DIR::FRONT] = matRot.Backward(); // SimpleMath 는 -Z 를 Forward 로 사용한다

	// 부모가 없으면 로컬 방향이 곧 월드 방향이다
	Ptr<Object> pParent = GetOwner()->GetParent();
	if (nullptr == pParent.Get())
	{
		for (int i = 0; i < 3; ++i)
			m_WorldDir[i] = m_LocalDir[i];

		return;
	}

	// 부모의 월드 방향으로 크기가 섞이지 않은 회전행렬을 만든다
	Ptr<CTransform> pParentTransform = pParent->Transform();
	Matrix matParentRot(pParentTransform->GetWorldDir(DIR::RIGHT),
						pParentTransform->GetWorldDir(DIR::UP),
						pParentTransform->GetWorldDir(DIR::FRONT));

	for (int i = 0; i < 3; ++i)
		m_WorldDir[i] = XMVector3Normalize(XMVector3TransformNormal(m_LocalDir[i], matParentRot));

	if (m_IgnoreParentScale)
		m_matWorld *= GetParentWithoutScale(pParent.Get(), matParentRot);
	else
		m_matWorld *= pParentTransform->GetWorldMat();
}

void CTransform::Binding()
{
	static Ptr<ConstBuffer> pBuffer = Device::GetInst()->GetConstBuffer(CB_TYPE::TRANSFORM);	

	g_Trans.matWorld = m_matWorld;

	pBuffer->SetData(&g_Trans);
	pBuffer->Binding();
}
