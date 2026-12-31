#pragma once
#include "Entity.h"
#include "ImGui/imgui.h"

// 에디터에 표시되는 UI 의 단위
// 최상위 UI 는 창 하나가 되고, 자식 UI 는 부모 창 안의 영역이 된다
class EditorUI :
	public Entity
{
private:
	string					m_Title;	// 화면에 표시되는 제목 (UTF-8)
	string					m_FullName;	// 제목에 고유 ID 를 붙인 ImGui 의 ID
	bool					m_Active;	// false 면 자식까지 표시하지 않는다
	bool					m_OpenCenter;	// true 면 다음 Tick 에서 도킹하지 않고 화면 가운데에 연다
	ImVec2					m_OpenSize;		// 화면 가운데에 열 때의 창 크기

	EditorUI*				m_Parent;	// 부모 UI 를 가리킴
	vector<Ptr<EditorUI>>	m_vecChild;	// 자식 UI 들을 가리킴

public:
	GET(string, Title);
	GET(string, FullName);
	GET_SET(bool, Active);
	GET_SET(ImVec2, OpenSize);
	void SetTitle(const string& _Title);

public:
	void AddChild(Ptr<EditorUI> _Child);
	void ClearChild();
	EditorUI* GetParent() const { return m_Parent; }
	const vector<Ptr<EditorUI>>& GetChild() const { return m_vecChild; }

public:
	// 열려 있으면 앞으로 가져온다, 닫혀 있으면 아무것도 하지 않는다 (최상위 UI 전용)
	void Focus();
	// 닫혀 있으면 도킹하지 않은 창으로 메인 윈도우 가운데에 열고, 이미 열려 있으면 앞으로 가져온다
	void ShowCenter();

public:
	// 창(영역)을 열고, 내용을 작성하고, 닫는다
	virtual void Tick();
	// 창 안에 들어갈 버튼, 텍스트 등의 내용을 파생 클래스에서 작성한다
	virtual void Tick_UI() = 0;

public:
	explicit EditorUI(const string& _Title);
	EditorUI(const EditorUI&) = delete;
	virtual ~EditorUI();
};
