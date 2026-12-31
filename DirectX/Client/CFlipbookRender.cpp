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
	, m_CurIdx(-1)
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

bool CFlipbookRender::IsCurrent(UINT _Idx) const
{
	if (nullptr == m_Flipbook.Get() || _Idx >= GetFlipbookCount())
		return false;

	// 레벨 파일에서 불러온 직후에는 번호를 모르므로 플립북으로 비교한다
	if (m_CurIdx < 0)
		return m_vecFlipbook[_Idx].Get() == m_Flipbook.Get();

	return (UINT)m_CurIdx == _Idx;
}

void CFlipbookRender::SetFlipbook(UINT _Idx, Ptr<AFlipbook> _Flipbook)
{
	if (_Idx >= GetFlipbookCount() || nullptr == _Flipbook.Get() || 0 == _Flipbook->GetSpriteCount())
		return;

	// 현재 플립북을 교체하면 재생 설정은 유지하고 처음 프레임부터 보여준다
	if (IsCurrent(_Idx))
	{
		m_CurIdx = (int)_Idx;
		m_Flipbook = _Flipbook;
		m_Frame = 0.f;
	}

	m_vecFlipbook[_Idx] = _Flipbook;
}

void CFlipbookRender::Play(UINT _Idx, float _FPS, bool _Repeat)
{
	Ptr<AFlipbook> pFlipbook = GetFlipbook(_Idx);
	if (nullptr == pFlipbook.Get() || 0 == pFlipbook->GetSpriteCount() || _FPS <= 0.f)
		return;

	m_CurIdx = (int)_Idx;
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
