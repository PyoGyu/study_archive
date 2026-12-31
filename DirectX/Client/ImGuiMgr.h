#pragma once
#include "EditorUI.h"

// ImGui 를 관리
class ImGuiMgr
{
	SINGLE(ImGuiMgr);
private:
	vector<Ptr<EditorUI>>	m_vecUI;		// 에디터 UI 들
	bool					m_Initialized;	// 초기화 성공 여부
	bool					m_DockLayout;	// 기본 도킹 배치 완료 여부
	int						m_TitleBarHeight;	// ImGui 타이틀바 높이
	bool					m_TitleBarHovered;	// 마우스가 다른 UI 에 가려지지 않은 타이틀바 위에 있는지

public:
	void CreateContent();
	int Init();
	void Progress(); // 1프레임 진행
	bool IsEditingText() const;
	EditorUI* FindUI(const string& _Title) const; // 최상위 UI 를 제목으로 찾는다, 없으면 nullptr
	const vector<Ptr<EditorUI>>& GetUIs() const { return m_vecUI; }
	GET(int, TitleBarHeight);
	bool IsTitleBarHovered() const { return m_TitleBarHovered; }

private:
	void CreateEditorUI();	// 에디터 UI 생성

	void BeginFrame();		// 새 프레임 시작
	void TickDockSpace();	// 타이틀바와 도킹 영역
	void CreateDockLayout(UINT _DockID, float _Width, float _Height);	// 기본 도킹 배치
	void Tick();			// 최상위 UI 들을 호출
	void Render();			// 렌더타겟에 출력
};
