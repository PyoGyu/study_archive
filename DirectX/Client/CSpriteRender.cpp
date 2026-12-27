#include "pch.h"
#include "CSpriteRender.h"

#include "AssetMgr.h"
#include "CTransform.h"

CSpriteRender::CSpriteRender()
	: CRender(COMPONENT_TYPE::SPRITE_RENDER)
{
	SetMesh(FIND(AMesh, L"RectMesh"));
	SetMtrl(FIND(AMaterial, L"Sprite2DMtrl"));
}

CSpriteRender::~CSpriteRender()
{
}

void CSpriteRender::FinalTick()
{
}

void CSpriteRender::Render()
{
	// 렌더컴포넌트 소유자(오브젝트)의 Transform 에게 Binding 요청을 해야한다.
	GetOwner()->Transform()->Binding();

	Vec2 vAtlasResl = Vec2(m_Sprite->GetAtlas()->GetWidth(), m_Sprite->GetAtlas()->GetHeight());
	Vec2 vLeftTop = m_Sprite->GetLeftTop();
	Vec2 vSlice = m_Sprite->GetSlice();

	if (vSlice.x <= 0.f || vSlice.y <= 0.f)
		return;

	Vec2 vBackgroundSize = m_Sprite->GetBackgroundSize();
	if (vBackgroundSize.x <= 0.f || vBackgroundSize.y <= 0.f)
		vBackgroundSize = vSlice;

	Vec2 vCanvasRatio = vBackgroundSize / vSlice;
	Vec2 vOffset = m_Sprite->GetOffset();
	vOffset /= vSlice;

	vLeftTop /= vAtlasResl;
	vSlice /= vAtlasResl;

	GetMtrl()->SetTexture(TEX_PARAM::TEX_0, m_Sprite->GetAtlas());
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_0, &vLeftTop);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_1, &vSlice);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_2, &vOffset);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_3, &vCanvasRatio);

	GetMtrl()->Binding();

	// 사용할 메쉬(도형) 설정 및 렌더링 시작
	GetMesh()->Render();
}