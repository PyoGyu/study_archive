#include "pch.h"
#include "CFlipbookRender.h"

#include "AssetMgr.h"
#include "CTransform.h"
#include "TimeMgr.h"

CFlipbookRender::CFlipbookRender()
	: CRender(COMPONENT_TYPE::FLIPBOOK_RENDER)
	, m_FPS(10.f)
	, m_Frame(0.f)
	, m_Repeat(true)
	, m_Playing(false)
	, m_PlaySpeed(1.f)
	, m_Paused(false)
{
	SetMesh(FIND(AMesh, L"RectMesh"));
	SetMtrl(FIND(AMaterial, L"Sprite2DMtrl"));
}

CFlipbookRender::~CFlipbookRender()
{
}

void CFlipbookRender::AddFlipbook(Ptr<AFlipbook> _Flipbook)
{
	// FIND 실패로 들어온 nullptr을 여기서 잡는다
	assert(_Flipbook.Get());

	m_vecFlipbook.push_back(_Flipbook);
}

Ptr<AFlipbook> CFlipbookRender::GetFlipbook(UINT _Idx) const
{
	if (_Idx >= m_vecFlipbook.size())
		return nullptr;

	return m_vecFlipbook[_Idx];
}

void CFlipbookRender::Play(UINT _Idx, float _FPS, bool _Repeat)
{
	Ptr<AFlipbook> pFlipbook = GetFlipbook(_Idx);
	if (nullptr == pFlipbook.Get())
		return;

	m_FPS = _FPS;
	m_Repeat = _Repeat;

	// 이미 재생 중인 플립북이면 처음으로 되돌리지 않는다
	if (m_Playing && m_Flipbook.Get() == pFlipbook.Get())
		return;

	m_Flipbook = pFlipbook;
	m_Frame = 0.f;
	m_Playing = true;
}

void CFlipbookRender::Stop()
{
	// 현재 프레임은 화면에 유지된다
	m_Playing = false;
}

void CFlipbookRender::FinalTick()
{
	if (!m_Playing || m_Paused || m_FPS <= 0.f)
		return;

	UINT SpriteCount = m_Flipbook->GetSpriteCount();
	if (SpriteCount == 0)
		return;

	m_Frame += DT * m_FPS * m_PlaySpeed;

	if (m_Frame < (float)SpriteCount)
		return;

	if (m_Repeat)
	{
		m_Frame = fmodf(m_Frame, (float)SpriteCount);
	}
	else
	{
		// 마지막 프레임에서 멈춘다
		m_Frame = (float)(SpriteCount - 1);
		m_Playing = false;
	}
}

void CFlipbookRender::Render()
{
	if (nullptr == m_Flipbook.Get())
		return;

	Ptr<ASprite> pSprite = m_Flipbook->GetSprite((UINT)m_Frame);
	if (nullptr == pSprite.Get())
		return;

	GetOwner()->Transform()->Binding();

	Vec2 vAtlasResl = Vec2(pSprite->GetAtlas()->GetWidth(), pSprite->GetAtlas()->GetHeight());
	Vec2 vLeftTop = pSprite->GetLeftTop();
	Vec2 vSlice = pSprite->GetSlice();

	if (vSlice.x <= 0.f || vSlice.y <= 0.f)
		return;

	Vec2 vBackgroundSize = pSprite->GetBackgroundSize();
	if (vBackgroundSize.x <= 0.f || vBackgroundSize.y <= 0.f)
		vBackgroundSize = vSlice;

	Vec2 vCanvasRatio = vBackgroundSize / vSlice;
	Vec2 vOffset = pSprite->GetOffset();
	vOffset /= vSlice;

	vLeftTop /= vAtlasResl;
	vSlice /= vAtlasResl;

	GetMtrl()->SetTexture(TEX_PARAM::TEX_0, pSprite->GetAtlas());
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_0, &vLeftTop);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_1, &vSlice);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_2, &vOffset);
	GetMtrl()->SetScalarParam(SCALAR_PARAM::VEC2_3, &vCanvasRatio);

	GetMtrl()->Binding();

	GetMesh()->Render();
}
