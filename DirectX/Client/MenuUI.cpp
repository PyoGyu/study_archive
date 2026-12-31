#include "pch.h"
#include "MenuUI.h"

#include "ImGuiMgr.h"

MenuUI::MenuUI()
	: EditorUI("Menu")
{
}

MenuUI::~MenuUI()
{
}

void MenuUI::Tick()
{
	// 일반 창 대신 메인 메뉴바를 연다
	if (ImGui::BeginMainMenuBar())
	{
		Tick_UI();
		ImGui::EndMainMenuBar();
	}
}

void MenuUI::Tick_UI()
{
	if (ImGui::BeginMenu("Window"))
	{
		// 등록된 UI 를 모두 보여주고, 열려 있는 UI 에는 체크 표시를 한다
		const vector<Ptr<EditorUI>>& vecUI = ImGuiMgr::GetInst()->GetUIs();
		for (size_t i = 0; i < vecUI.size(); ++i)
		{
			// 메뉴바 자신은 제외
			if (this == vecUI[i].Get())
				continue;

			if (ImGui::MenuItem(vecUI[i]->GetTitle().c_str(), nullptr, vecUI[i]->GetActive()))
				vecUI[i]->ShowCenter();
		}

		ImGui::EndMenu();
	}
}
