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
	// 렌더컴포넌트 소유자(오브젝트)의 Transform 에게 Binding 요청을 해야한다.
	GetOwner()->Transform()->Binding();

	GetShader()->Binding();
	GetMesh()->Render();
	
}