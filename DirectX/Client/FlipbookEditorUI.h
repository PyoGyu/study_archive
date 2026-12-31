#pragma once
#include "EditorUI.h"
#include "AFlipbook.h"

// 스프라이트를 타임라인에 배치해서 플립북을 만들고 수정하는 UI
class FlipbookEditorUI :
	public EditorUI
{
private:
	Ptr<AFlipbook>			m_Opened;		// 수정 중인 기존 플립북, 새로 만드는 중이면 nullptr
	vector<Ptr<ASprite>>	m_vecSprite;	// 타임라인, 저장하기 전까지는 에셋에 반영하지 않는다

	float					m_Frame;		// 현재 위치, 정수 부분이 프레임 번호
	float					m_FPS;			// 미리보기 전용 재생 속도
	bool					m_Playing;
	bool					m_ScrollToEnd;	// 프레임을 추가하면 타임라인 끝으로 스크롤

	ImGuiTextFilter			m_Filter;		// 스프라이트 검색어
	char					m_NameBuffer[128];	// 저장할 이름 (UTF-8)
	string					m_Message;		// 저장 결과

private:
	void SetFlipbook(Ptr<AFlipbook> _Flipbook);	// nullptr 이면 새로 만들기
	void SaveFlipbook();

	void Tick_Menu();		// 새로 만들기, 열기, 저장
	void Tick_Preview();	// 미리보기 재생
	void Tick_SpriteList();	// 추가할 스프라이트 목록
	void Tick_Timeline();	// 프레임 배치

public:
	virtual void Tick_UI() override;

public:
	FlipbookEditorUI();
	virtual ~FlipbookEditorUI();
};
