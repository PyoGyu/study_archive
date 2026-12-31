#include "pch.h"
#include "CFlipbookRender.h"

#include "AssetMgr.h"
#include "TimeMgr.h"
#include <cmath>

CFlipbookRender::CFlipbookRender()
	: CRender(COMPONENT_TYPE::FLIPBOOK_RENDER)
	, m_FPS(0.f)
	, m_Frame(0.f)
	, m_Repeat(false)
	, m_Playing(false)
{
	SetMesh(FIND(AMesh, L"RectMesh"));
	SetMtrl(FIND(AMaterial, L"Sprite2DMtrl"));
}

CFlipbookRender::~CFlipbookRender()
{}

void CFlipbookRender::AddFlipbook(Ptr<AFlipbook> _Flipbook)
{
	if (nullptr != _Flipbook.Get())
		m_vecFlipbook.push_back(_Flipbook);
}

Ptr<AFlipbook> CFlipbookRender::GetFlipbook(UINT _Idx) const
{
	if (_Idx >= GetFlipbookCount())
		return nullptr;

	return m_vecFlipbook[_Idx];
}

void CFlipbookRender::Play(UINT _Idx, float _FPS, bool _Repeat)
{
	Ptr<AFlipbook> pFlipbook = GetFlipbook(_Idx);
	if (nullptr == pFlipbook.Get() || 0 == pFlipbook->GetSpriteCount() || _FPS <= 0.f)
		return;

	m_Flipbook = pFlipbook;
	m_FPS = _FPS;
	m_Frame = 0.f;
	m_Repeat = _Repeat;
	m_Playing = true;
}

void CFlipbookRender::Stop()
{
	m_Playing = false;
}

void CFlipbookRender::FinalTick()
{
	if (!m_Playing)
		return;

	UINT iCount = m_Flipbook->GetSpriteCount();
	m_Frame += DT * m_FPS;

	if (m_Frame >= iCount)
	{
		if (m_Repeat)
			m_Frame = fmodf(m_Frame, (float)iCount);
		else
		{
			m_Frame = (float)(iCount - 1);
			Stop();
		}
	}
}

void CFlipbookRender::Render()
{
	if (nullptr == m_Flipbook.Get())
		return;

	RenderSprite(m_Flipbook->GetSprite((UINT)m_Frame));
}
