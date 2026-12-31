#include "pch.h"
#include "FlipbookEditorUI.h"

#include "AssetMgr.h"
#include "PathMgr.h"
#include "ImGuiMgr.h"
#include "ComponentUI.h"
#include "Content.h"
#include <cmath>

// 타임라인 한 칸의 크기
static const float CELL_SIZE = 64.f;

// 지정한 영역 가운데에 스프라이트를 비율에 맞춰 그린다
// _Background 가 true 면 게임처럼 BackgroundSize 와 Offset 을 적용하고, false 면 잘라낸 부분만 채워서 그린다
static void DrawSprite(ASprite* _Sprite, const ImVec2& _Pos, const ImVec2& _Size, bool _Background)
{
	if (nullptr == _Sprite || nullptr == _Sprite->GetAtlas().Get() || nullptr == _Sprite->GetAtlas()->GetSRV().Get())
		return;

	const Vec2 vAtlas = Vec2(_Sprite->GetAtlas()->GetWidth(), _Sprite->GetAtlas()->GetHeight());
	const Vec2 vLeftTop = _Sprite->GetLeftTop();
	const Vec2 vSlice = _Sprite->GetSlice();
	if (vAtlas.x <= 0.f || vAtlas.y <= 0.f || vSlice.x <= 0.f || vSlice.y <= 0.f)
		return;

	Vec2 vArea = vSlice;
	Vec2 vOffset = Vec2(0.f, 0.f);
	if (_Background)
	{
		const Vec2 vBackground = _Sprite->GetBackgroundSize();
		if (0.f < vBackground.x && 0.f < vBackground.y)
			vArea = vBackground;
		vOffset = _Sprite->GetOffset();
	}

	const float fRatio = min(_Size.x / vArea.x, _Size.y / vArea.y);
	const ImVec2 vCenter = ImVec2(_Pos.x + _Size.x * 0.5f, _Pos.y + _Size.y * 0.5f);
	const ImVec2 vHalf = ImVec2(vArea.x * fRatio * 0.5f, vArea.y * fRatio * 0.5f);

	// Offset 은 +y 가 위쪽이다
	const ImVec2 vMin = ImVec2(vCenter.x + (vOffset.x - vSlice.x * 0.5f) * fRatio, vCenter.y - (vOffset.y + vSlice.y * 0.5f) * fRatio);
	const ImVec2 vMax = ImVec2(vMin.x + vSlice.x * fRatio, vMin.y + vSlice.y * fRatio);
	const ImVec2 vUV0 = ImVec2(vLeftTop.x / vAtlas.x, vLeftTop.y / vAtlas.y);
	const ImVec2 vUV1 = ImVec2((vLeftTop.x + vSlice.x) / vAtlas.x, (vLeftTop.y + vSlice.y) / vAtlas.y);

	// 배경 영역을 벗어난 부분은 게임에서도 보이지 않는다
	ImDrawList* pDrawList = ImGui::GetWindowDrawList();
	pDrawList->PushClipRect(ImVec2(vCenter.x - vHalf.x, vCenter.y - vHalf.y), ImVec2(vCenter.x + vHalf.x, vCenter.y + vHalf.y), true);
	pDrawList->AddImage((ImTextureID)_Sprite->GetAtlas()->GetSRV().Get(), vMin, vMax, vUV0, vUV1);
	pDrawList->PopClipRect();
}

FlipbookEditorUI::FlipbookEditorUI()
	: EditorUI("FlipbookEditor")
	, m_Frame(0.f)
	, m_FPS(10.f)
	, m_Playing(false)
	, m_ScrollToEnd(false)
	, m_NameBuffer{}
{
	// 시작할 때는 닫아 두고, Window 메뉴에서 연다
	SetOpenSize(ImVec2(900.f, 600.f));
	SetActive(false);
}

FlipbookEditorUI::~FlipbookEditorUI()
{
}

void FlipbookEditorUI::SetFlipbook(Ptr<AFlipbook> _Flipbook)
{
	m_Opened = _Flipbook;
	m_vecSprite.clear();
	m_Frame = 0.f;
	m_Playing = false;
	m_NameBuffer[0] = 0;
	m_Message.clear();

	if (nullptr == m_Opened.Get())
		return;

	m_vecSprite = m_Opened->GetSprites();
	strncpy_s(m_NameBuffer, AssetLabel(m_Opened.Get()).c_str(), _TRUNCATE);
}

void FlipbookEditorUI::SaveFlipbook()
{
	wstring strPath;
	if (nullptr != m_Opened.Get() && AssetLabel(m_Opened.Get()) == m_NameBuffer)
	{
		strPath = m_Opened->GetKey();
	}
	else
	{
		// 폴더 구분자 등 파일 이름에 쓸 수 없는 문자는 막는다
		wchar_t szName[128] = {};
		MultiByteToWideChar(CP_UTF8, 0, m_NameBuffer, -1, szName, 128);
		const wstring strName = szName;
		if (strName.empty() || wstring::npos != strName.find_first_of(L"\\/:*?\"<>|")
			|| wstring::npos != strName.find(L"..") || L' ' == strName.front())
		{
			m_Message = "Invalid name";
			return;
		}

		// 열어 둔 플립북이 아닌 다른 플립북은 덮어쓰지 않는다
		strPath = L"\\Flipbook\\" + strName + L".flipbook";
		const wstring strFullPath = wstring(CONTENT_PATH) + strPath;
		Ptr<AFlipbook> pExist = FIND(AFlipbook, strPath);
		if (nullptr != pExist.Get() && pExist.Get() == m_Opened.Get())
		{
			strPath = m_Opened->GetKey();
		}
		else if (nullptr != pExist.Get()
			|| INVALID_FILE_ATTRIBUTES != GetFileAttributesW(strFullPath.c_str())
			|| INVALID_FILE_ATTRIBUTES != GetFileAttributesW((strFullPath + L".meta").c_str()))
		{
			m_Message = "Name already exists";
			return;
		}
		else
		{
			// 새 플립북으로 저장
			Ptr<AFlipbook> pFlipbook = new AFlipbook;
			pFlipbook->SetName(strName);
			pFlipbook->SetSprites(m_vecSprite);
			if (FAILED(pFlipbook->Save(strPath)))
			{
				m_Message = "Save failed";
				return;
			}

			// 다시 실행하지 않아도 바로 사용할 수 있게 등록하고, Content 목록에도 추가한다
			AssetMgr::GetInst()->AddAsset(strPath, pFlipbook.Get());
			Content* pContent = dynamic_cast<Content*>(ImGuiMgr::GetInst()->FindUI("Content"));
			if (nullptr != pContent)
				pContent->AddEntry(strPath, ASSET_TYPE::FLIPBOOK);

			// 이어서 수정하고 다시 저장할 수 있게 한다
			m_Opened = pFlipbook;
			m_Message = "Saved";
			return;
		}
	}

	// 열어 둔 플립북을 덮어쓴다, 저장에 실패하면 원래대로 되돌린다
	const vector<Ptr<ASprite>> vecPrev = m_Opened->GetSprites();
	m_Opened->SetSprites(m_vecSprite);
	if (FAILED(m_Opened->Save(strPath)))
	{
		m_Opened->SetSprites(vecPrev);
		m_Message = "Save failed";
		return;
	}

	m_Message = "Saved";
}

void FlipbookEditorUI::Tick_UI()
{
	Tick_Menu();
	ImGui::Separator();

	// 아래쪽 타임라인의 높이를 먼저 정하고, 남은 공간을 미리보기와 스프라이트 목록이 나눠 쓴다
	const ImGuiStyle& style = ImGui::GetStyle();
	const float fTimeline = ImGui::GetFrameHeightWithSpacing() + CELL_SIZE + style.WindowPadding.y * 2.f + style.ScrollbarSize;
	const ImVec2 vRegion = ImGui::GetContentRegionAvail();
	const float fHeight = max(120.f, vRegion.y - fTimeline - style.ItemSpacing.y);
	const float fListWidth = max(150.f, vRegion.x * 0.3f);

	if (ImGui::BeginChild("##Preview", ImVec2(max(100.f, vRegion.x - fListWidth - style.ItemSpacing.x), fHeight), ImGuiChildFlags_Borders))
		Tick_Preview();
	ImGui::EndChild();

	ImGui::SameLine();

	if (ImGui::BeginChild("##Sprites", ImVec2(0.f, fHeight), ImGuiChildFlags_Borders))
		Tick_SpriteList();
	ImGui::EndChild();

	Tick_Timeline();
}

void FlipbookEditorUI::Tick_Menu()
{
	if (ImGui::Button("New"))
		SetFlipbook(nullptr);

	ImGui::SameLine();
	ImGui::TextUnformatted("Open");
	ImGui::SameLine();
	ImGui::SetNextItemWidth(200.f);

	Ptr<Asset> pSelected = nullptr;
	if (AssetCombo("##Open", ASSET_TYPE::FLIPBOOK, m_Opened.Get(), false, pSelected))
		SetFlipbook(static_cast<AFlipbook*>(pSelected.Get()));

	ImGui::SameLine();
	ImGui::TextUnformatted("Name");
	ImGui::SameLine();
	ImGui::SetNextItemWidth(200.f);
	if (ImGui::InputText("##Name", m_NameBuffer, sizeof(m_NameBuffer)))
		m_Message.clear();

	// 스프라이트가 없는 플립북은 재생할 수 없으므로 저장하지 않는다
	ImGui::SameLine();
	ImGui::BeginDisabled(m_vecSprite.empty() || 0 == m_NameBuffer[0]);
	if (ImGui::Button("Save"))
		SaveFlipbook();
	ImGui::EndDisabled();

	if (!m_Message.empty())
	{
		ImGui::SameLine();
		ImGui::TextUnformatted(m_Message.c_str());
	}
}

void FlipbookEditorUI::Tick_Preview()
{
	const int iCount = (int)m_vecSprite.size();
	if (0 == iCount)
		m_Playing = false;

	if (m_Playing)
	{
		m_Frame += ImGui::GetIO().DeltaTime * m_FPS;
		if (m_Frame >= iCount)
			m_Frame = fmodf(m_Frame, (float)iCount);
	}

	// 재생 버튼이 들어갈 한 줄을 남기고 스프라이트를 그린다
	const ImVec2 vRegion = ImGui::GetContentRegionAvail();
	const ImVec2 vSize = ImVec2(max(1.f, vRegion.x), max(1.f, vRegion.y - ImGui::GetFrameHeightWithSpacing()));
	const ImVec2 vPos = ImGui::GetCursorScreenPos();
	ImGui::Dummy(vSize);
	if (0 < iCount)
		DrawSprite(m_vecSprite[(int)m_Frame].Get(), vPos, vSize, true);

	ImGui::BeginDisabled(0 == iCount);
	if (ImGui::Button(m_Playing ? "Stop" : "Play"))
		m_Playing = !m_Playing;
	ImGui::EndDisabled();

	ImGui::SameLine();
	ImGui::SetNextItemWidth(100.f);
	ImGui::DragFloat("FPS (Preview)", &m_FPS, 0.1f, 1.f, 60.f, "%.1f", ImGuiSliderFlags_AlwaysClamp);

	if (0 < iCount)
	{
		ImGui::SameLine();
		ImGui::Text("%d / %d", (int)m_Frame + 1, iCount);
	}
}

void FlipbookEditorUI::Tick_SpriteList()
{
	ImGui::SetNextItemWidth(-FLT_MIN);
	if (ImGui::InputTextWithHint("##Search", "Search", m_Filter.InputBuf, sizeof(m_Filter.InputBuf)))
		m_Filter.Build();

	// 검색칸은 고정하고 목록만 스크롤한다
	if (ImGui::BeginChild("##List"))
	{
		for (auto& pair : AssetMgr::GetInst()->m_Asset[(UINT)ASSET_TYPE::SPRITE])
		{
			ASprite* pSprite = static_cast<ASprite*>(pair.second.Get());
			const string label = AssetLabel(pSprite);
			if (!m_Filter.PassFilter(label.c_str()))
				continue;

			// 클릭한 스프라이트를 타임라인 끝에 추가한다
			ImGui::PushID(pSprite);
			if (ImGui::Selectable(label.c_str()))
			{
				m_vecSprite.push_back(pSprite);
				m_ScrollToEnd = true;
				m_Message.clear();
				if (!m_Playing)
					m_Frame = (float)(m_vecSprite.size() - 1);
			}
			ImGui::PopID();
		}
	}
	ImGui::EndChild();
}

void FlipbookEditorUI::Tick_Timeline()
{
	ImGui::AlignTextToFramePadding();
	ImGui::Text("Timeline: %d", (int)m_vecSprite.size());
	ImGui::SameLine();

	// 재생 중에는 현재 프레임이 계속 바뀌므로 삭제를 막는다
	ImGui::BeginDisabled(m_vecSprite.empty() || m_Playing);
	if (ImGui::Button("Delete Frame"))
	{
		m_vecSprite.erase(m_vecSprite.begin() + (int)m_Frame);
		m_Frame = (float)max(0, min((int)m_Frame, (int)m_vecSprite.size() - 1));
		m_Message.clear();
	}
	ImGui::EndDisabled();

	int iFrom = -1;
	int iTo = -1;

	if (ImGui::BeginChild("##Timeline", ImVec2(0.f, 0.f), ImGuiChildFlags_Borders, ImGuiWindowFlags_HorizontalScrollbar))
	{
		ImDrawList* pDrawList = ImGui::GetWindowDrawList();
		for (int i = 0; i < (int)m_vecSprite.size(); ++i)
		{
			if (0 < i)
				ImGui::SameLine();

			ImGui::PushID(i);
			const ImVec2 vPos = ImGui::GetCursorScreenPos();
			const ImVec2 vEnd = ImVec2(vPos.x + CELL_SIZE, vPos.y + CELL_SIZE);

			// 클릭하면 재생을 멈추고 해당 프레임을 보여준다
			if (ImGui::InvisibleButton("##Frame", ImVec2(CELL_SIZE, CELL_SIZE)))
			{
				m_Playing = false;
				m_Frame = (float)i;
			}

			if (ImGui::IsItemHovered())
				ImGui::SetTooltip("%s", AssetLabel(m_vecSprite[i].Get()).c_str());

			// 다른 칸으로 끌어다 놓으면 그 자리로 옮긴다
			if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceNoPreviewTooltip))
			{
				ImGui::SetDragDropPayload("FLIPBOOK_FRAME", &i, sizeof(int));
				ImGui::EndDragDropSource();
			}
			if (ImGui::BeginDragDropTarget())
			{
				if (const ImGuiPayload* pPayload = ImGui::AcceptDragDropPayload("FLIPBOOK_FRAME"))
				{
					iFrom = *(const int*)pPayload->Data;
					iTo = i;
				}
				ImGui::EndDragDropTarget();
			}

			const bool bCurrent = i == (int)m_Frame;
			pDrawList->AddRectFilled(vPos, vEnd, IM_COL32(45, 45, 50, 255));
			DrawSprite(m_vecSprite[i].Get(), vPos, ImVec2(CELL_SIZE, CELL_SIZE), false);
			pDrawList->AddRect(vPos, vEnd, bCurrent ? IM_COL32(255, 255, 0, 255) : IM_COL32(90, 90, 100, 255), 0.f, 0, bCurrent ? 2.f : 1.f);
			pDrawList->AddText(ImVec2(vPos.x + 4.f, vPos.y + 2.f), IM_COL32(255, 255, 255, 255), to_string(i).c_str());

			if (m_ScrollToEnd && i == (int)m_vecSprite.size() - 1)
			{
				ImGui::SetScrollHereX(1.f);
				m_ScrollToEnd = false;
			}
			ImGui::PopID();
		}
	}
	ImGui::EndChild();

	// 목록을 모두 그린 뒤에 순서를 바꾼다
	const int iCount = (int)m_vecSprite.size();
	if (0 <= iFrom && iFrom < iCount && 0 <= iTo && iFrom != iTo)
	{
		Ptr<ASprite> pSprite = m_vecSprite[iFrom];
		m_vecSprite.erase(m_vecSprite.begin() + iFrom);
		m_vecSprite.insert(m_vecSprite.begin() + iTo, pSprite);
		m_Message.clear();
		if (!m_Playing)
			m_Frame = (float)iTo;
	}
}
