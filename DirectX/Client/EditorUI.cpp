#include "pch.h"
#include "EditorUI.h"

ULONGLONG EditorUI::g_NextID = 0;

EditorUI::EditorUI(const string& _Title)
	: m_ID(g_NextID++)
	, m_Active(true)
	, m_Parent(nullptr)
{
	SetTitle(_Title);
}

EditorUI::~EditorUI()
{
	ClearChild();
}

void EditorUI::ClearChild()
{
	// 다른 곳에서 자식을 참조 중이면 살아있으므로, 부모 연결을 먼저 끊는다
	for (size_t i = 0; i < m_vecChild.size(); ++i)
		m_vecChild[i]->m_Parent = nullptr;

	m_vecChild.clear();
}

void EditorUI::SetTitle(const string& _Title)
{
	m_Title = _Title;
	m_FullName = m_Title + "##" + to_string(m_ID);
}

void EditorUI::AddChild(Ptr<EditorUI> _Child)
{
	// 이미 부모가 있는 UI 라면 AddChild 취소
	if (nullptr == _Child.Get() || nullptr != _Child->m_Parent)
		return;

	// 자기 자신이나 조상을 자식으로 넣으면 계층이 순환하므로 취소
	for (EditorUI* pUI = this; nullptr != pUI; pUI = pUI->m_Parent)
	{
		if (pUI == _Child.Get())
			return;
	}

	m_vecChild.push_back(_Child);
	_Child->m_Parent = this;
}

void EditorUI::Tick()
{
	if (!m_Active)
		return;

	const bool bRoot = nullptr == m_Parent;
	bool bVisible;

	// 최상위 UI 는 창, 자식 UI 는 부모 창 안의 영역으로 연다
	if (bRoot)
	{
		// 저장된 크기가 없는 첫 실행에만 적용된다
		ImGui::SetNextWindowSize(ImVec2(320.f, 200.f), ImGuiCond_FirstUseEver);

		// 창의 닫기 버튼을 누르면 m_Active 가 false 가 된다
		bVisible = ImGui::Begin(m_FullName.c_str(), &m_Active);
	}
	else
	{
		bVisible = ImGui::BeginChild(m_FullName.c_str(), ImVec2(0.f, 0.f), ImGuiChildFlags_AutoResizeY);
	}

	// 접혀 있거나 가려진 창이면 내용을 작성하지 않는다
	if (bVisible)
	{
		Tick_UI();

		for (size_t i = 0; i < m_vecChild.size(); ++i)
			m_vecChild[i]->Tick();
	}

	// 반환값과 상관없이 항상 닫아야 한다
	if (bRoot)
		ImGui::End();
	else
		ImGui::EndChild();
}
