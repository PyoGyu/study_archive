#include "pch.h"
#include "CRender.h"

#include "ASprite.h"
#include "Object.h"
#include "CTransform.h"

CRender::CRender(COMPONENT_TYPE _Type)
	: Component(_Type)
{}

void CRender::RenderSprite(Ptr<ASprite> _Sprite)
{
	// 렌더컴포넌트 소유자(오브젝트)의 Transform 에게 Binding 요청을 해야한다.
	if (nullptr == _Sprite.Get() || nullptr == _Sprite->GetAtlas().Get())
		return;

	GetOwner()->Transform()->Binding();

	Vec2 vAtlasResl = Vec2(_Sprite->GetAtlas()->GetWidth(), _Sprite->GetAtlas()->GetHeight());
	Vec2 vLeftTop = _Sprite->GetLeftTop();
	Vec2 vSlice = _Sprite->GetSlice();

	if (vSlice.x <= 0.f || vSlice.y <= 0.f)
		return;

	Vec2 vBackgroundSize = _Sprite->GetBackgroundSize();
	if (vBackgroundSize.x <= 0.f || vBackgroundSize.y <= 0.f)
		vBackgroundSize = vSlice;

	if (vAtlasResl.x <= 0.f || vAtlasResl.y <= 0.f)
		return;

	Vec2 vTexel = Vec2(1.f, 1.f) / vAtlasResl;
	Vec2 vLeftTopUV = vLeftTop * vTexel;
	Vec2 vSliceUV = vSlice * vTexel;
	Vec2 vOffsetUV = _Sprite->GetOffset() * vTexel;
	Vec2 vBackgroundUV = vBackgroundSize * vTexel;

	// Clamp sampling to the centers of the first and last texels.
	Vec2 vHalfPixel(0.5f, 0.5f);
	Vec2 vMinUV = (vLeftTop + vHalfPixel) * vTexel;
	Vec2 vMaxUV = (vLeftTop + vSlice - vHalfPixel) * vTexel;
	Vec4 vSampleBounds(vMinUV.x, vMinUV.y, vMaxUV.x, vMaxUV.y);

	GetMtrl()->SetTexture(TEX_PARAM::TEX_0, _Sprite->GetAtlas());
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_0, &vLeftTopUV);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_1, &vSliceUV);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_2, &vOffsetUV);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_3, &vBackgroundUV);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC4_0, &vSampleBounds);

	GetMtrl()->Binding();

	// 사용할 메쉬(도형) 설정 및 렌더링 시작
	GetMesh()->Render();
}