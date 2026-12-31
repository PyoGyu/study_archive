#pragma once
#include "EditorUI.h"

// ImGui 를 관리
class ImGuiMgr
{
	SINGLE(ImGuiMgr);
private:
	vector<Ptr<EditorUI>>	m_vecUI;		// 에디터 UI 들
	bool					m_Initialized;	// 초기화 성공 여부

public:
	void CreateContent();
	int Init();
	void Progress(); // 1프레임 진행
	bool IsEditingText() const;

private:
	void CreateEditorUI();	// 에디터 UI 생성

	void BeginFrame();		// 새 프레임 시작
	void Tick();			// 최상위 UI 들을 호출
	void Render();			// 렌더타겟에 출력
};
