#include "pch.h"
#include "ImGuiMgr.h"
#include "Inspector.h"
#include "Outliner.h"
#include "Content.h"

#include "Engine.h"
#include "Device.h"
#include "LevelMgr.h"

#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_win32.h"
#include "ImGui/imgui_impl_dx11.h"

ImGuiMgr::ImGuiMgr()
	: m_Initialized(false)
{
}

ImGuiMgr::~ImGuiMgr()
{
	if (!m_Initialized)
		return;

	m_vecUI.clear();

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

int ImGuiMgr::Init()
{
	if (m_Initialized)
		return S_OK;

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	ImGui::StyleColorsDark();

	if (!ImGui_ImplWin32_Init(Engine::GetInst()->GetMainWnd()))
	{
		ImGui::DestroyContext();
		return E_FAIL;
	}

	if (!ImGui_ImplDX11_Init(DEVICE.Get(), CONTEXT.Get()))
	{
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
		return E_FAIL;
	}

	CreateEditorUI();

	m_Initialized = true;
	return S_OK;
}

void ImGuiMgr::CreateContent()
{
	m_vecUI.push_back(new Content);
}

void ImGuiMgr::CreateEditorUI()
{
	Ptr<Inspector> pInspector = new Inspector;
	pInspector->SetObject(LevelMgr::GetInst()->FindObject(L"Player"));
	m_vecUI.push_back(pInspector.Get());

	m_vecUI.push_back(new Outliner);
}

bool ImGuiMgr::IsEditingText() const
{
	return m_Initialized && ImGui::GetIO().WantCaptureKeyboard && ImGui::IsAnyItemActive();
}

void ImGuiMgr::Progress()
{
	BeginFrame();

	Tick();

	Render();
}

void ImGuiMgr::BeginFrame()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

void ImGuiMgr::Tick()
{
	for (size_t i = 0; i < m_vecUI.size(); ++i)
	{
		if (nullptr == m_vecUI[i]->GetParent())
			m_vecUI[i]->Tick();
	}
}

void ImGuiMgr::Render()
{
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}
