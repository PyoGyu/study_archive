#include "pch.h"
#include "ImGuiMgr.h"
#include "Inspector.h"
#include "Outliner.h"
#include "Content.h"
#include "ViewPortUI.h"
#include "SpriteEditorUI.h"
#include "FlipbookEditorUI.h"
#include "MenuUI.h"

#include "Engine.h"
#include "Device.h"
#include "LevelMgr.h"

#include "ImGui/imgui.h"
#include "ImGui/imgui_internal.h"
#include "ImGui/imgui_impl_win32.h"
#include "ImGui/imgui_impl_dx11.h"

ImGuiMgr::ImGuiMgr()
	: m_Initialized(false)
	, m_DockLayout(false)
	, m_TitleBarHeight(0)
	, m_TitleBarHovered(false)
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
	// UI 가 메인 윈도우 밖으로 나가면 별도의 윈도우로 분리되어 계속 보이게 한다
	io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
	ImGui::StyleColorsDark();

	// 분리된 윈도우는 둥근 모서리와 반투명 배경을 표현할 수 없으므로 각지고 불투명하게 맞춘다
	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowRounding = 0.f;
	style.Colors[ImGuiCol_WindowBg].w = 1.f;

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
	m_vecUI.push_back(new SpriteEditorUI);
	m_vecUI.push_back(new FlipbookEditorUI);

	m_vecUI.push_back(new Outliner);
	m_vecUI.push_back(new ViewPortUI);
	m_vecUI.push_back(new MenuUI);
}

bool ImGuiMgr::IsEditingText() const
{
	return m_Initialized && ImGui::GetIO().WantCaptureKeyboard && ImGui::IsAnyItemActive();
}

EditorUI* ImGuiMgr::FindUI(const string& _Title) const
{
	for (size_t i = 0; i < m_vecUI.size(); ++i)
	{
		if (m_vecUI[i]->GetTitle() == _Title)
			return m_vecUI[i].Get();
	}

	return nullptr;
}

void ImGuiMgr::Progress()
{
	BeginFrame();

	TickDockSpace();
	Tick();

	Render();
}

void ImGuiMgr::BeginFrame()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

void ImGuiMgr::TickDockSpace()
{
	// 메인 윈도우 전체를 덮는 창을 만들고, 그 창의 타이틀바를 메인 윈도우의 타이틀바로 사용한다
	ImGuiViewportP* pViewport = (ImGuiViewportP*)ImGui::GetMainViewport();
	ImGui::SetNextWindowViewport(pViewport->ID);
	ImGui::SetNextWindowPos(pViewport->Pos);
	ImGui::SetNextWindowSize(pViewport->Size);

	const ImGuiWindowFlags Flags = ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoMove
		| ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings
		| ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.f, 8.f));

	bool bOpen = true;
	ImGui::Begin("Game###EditorHost", &bOpen, Flags);
	m_TitleBarHeight = (int)ImGui::GetFrameHeight();

	ImGui::PopStyleVar(3);

	// 타이틀바 위에 다른 UI 가 겹쳐 있으면, 메인 윈도우 대신 그 UI 가 마우스에 반응해야 한다
	m_TitleBarHovered = ImGui::GetCurrentContext()->HoveredWindow == ImGui::GetCurrentWindow();

	// 닫기 버튼을 누르면 메인 윈도우를 종료한다
	if (!bOpen)
		PostMessage(Engine::GetInst()->GetMainWnd(), WM_CLOSE, 0, 0);

	// 메뉴바가 타이틀바 아래에 놓이게 하고, 도킹 영역은 메뉴바 아래부터 시작한다
	pViewport->BuildWorkInsetMin.y += (float)m_TitleBarHeight;
	ImGui::SetCursorPosY(ImGui::GetCursorPosY() + ImGui::GetFrameHeight());

	const ImGuiID DockID = ImGui::GetID("EditorDockSpace");
	const ImVec2 vSize = ImGui::GetContentRegionAvail();
	if (!m_DockLayout && vSize.x > 0.f && vSize.y > 0.f)
	{
		CreateDockLayout(DockID, vSize.x, vSize.y);
		m_DockLayout = true;
	}

	ImGui::DockSpace(DockID);
	ImGui::End();
}

void ImGuiMgr::CreateDockLayout(UINT _DockID, float _Width, float _Height)
{
	ImGui::DockBuilderRemoveNode(_DockID);
	ImGui::DockBuilderAddNode(_DockID, ImGuiDockNodeFlags_DockSpace);
	ImGui::DockBuilderSetNodeSize(_DockID, ImVec2(_Width, _Height));

	// 영역을 나누고 남은 가운데를 ViewPort 가 사용한다
	ImGuiID Center = _DockID;
	const ImGuiID Bottom = ImGui::DockBuilderSplitNode(Center, ImGuiDir_Down, 0.25f, nullptr, &Center);
	const ImGuiID Left = ImGui::DockBuilderSplitNode(Center, ImGuiDir_Left, 0.2f, nullptr, &Center);
	const ImGuiID Right = ImGui::DockBuilderSplitNode(Center, ImGuiDir_Right, 0.3f, nullptr, &Center);

	ImGuiID InspectorTab = 0;
	for (size_t i = 0; i < m_vecUI.size(); ++i)
	{
		const string Title = m_vecUI[i]->GetTitle();
		ImGuiID NodeID = 0;

		if (Title == "Outliner")
			NodeID = Left;
		else if (Title == "Inspector")
		{
			NodeID = Right;
			// ImGui 가 창의 탭 ID 를 만드는 방식과 같게 계산한다 (ImGuiWindow::TabId)
			InspectorTab = ImHashStr("#TAB", 0, ImHashStr(m_vecUI[i]->GetFullName().c_str()));
		}
		else if (Title == "SpriteEditor")
			NodeID = Right;
		else if (Title == "Content")
			NodeID = Bottom;
		else if (Title == "ViewPort")
			NodeID = Center;
		else
			continue;

		ImGui::DockBuilderDockWindow(m_vecUI[i]->GetFullName().c_str(), NodeID);
	}

	// Inspector 와 SpriteEditor 는 같은 자리를 탭으로 나눠 쓰고, 처음에는 Inspector 를 보여준다
	if (ImGuiDockNode* pNode = ImGui::DockBuilderGetNode(Right))
		pNode->SelectedTabId = InspectorTab;

	ImGui::DockBuilderFinish(_DockID);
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

	if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		// 분리된 윈도우를 그리면 렌더타겟이 바뀌므로, 메인 렌더타겟을 저장했다가 복구한다
		ComPtr<ID3D11RenderTargetView> pRTV;
		ComPtr<ID3D11DepthStencilView> pDSV;
		CONTEXT->OMGetRenderTargets(1, pRTV.GetAddressOf(), pDSV.GetAddressOf());

		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();

		CONTEXT->OMSetRenderTargets(1, pRTV.GetAddressOf(), pDSV.Get());
	}
}
