#include "pch.h"
#include "CMeshRender.h"
#include "Object.h"

CMeshRender::CMeshRender() 
	: CRender(COMPONENT_TYPE::MESH_RENDER)
{
}

CMeshRender::~CMeshRender()
{
}

void CMeshRender::FinalTick()
{
}

void CMeshRender::Render()
{
	if (nullptr == GetMesh() || nullptr == GetMtrl() || nullptr == GetMtrl()->GetShader())
		return;

	// 렌더컴포넌트 소유자(오브젝트)의 Transform 에게 Binding 요청을 해야한다.
	GetOwner()->Transform()->Binding();

	// 사용할 파이프라인 설정
	GetMtrl()->Binding();

	// 사용할 메쉬(도형) 설정 및 렌더링 시작
	GetMesh()->Render();
	
}