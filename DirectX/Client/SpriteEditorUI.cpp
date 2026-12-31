#include "pch.h"
#include "SpriteEditorUI.h"

#include "AssetMgr.h"
#include "PathMgr.h"
#include "ImGuiMgr.h"
#include "Content.h"
#include <cmath>

SpriteEditorUI::SpriteEditorUI()
	: EditorUI("SpriteEditor")
	, m_LeftTop{}
	, m_Slice{}
	, m_DragStart(0.f, 0.f)
	, m_Offset(0.f, 0.f)
	, m_BackgroundSize(0.f, 0.f)
	, m_SpriteName{}
{
}

SpriteEditorUI::~SpriteEditorUI()
{
}

void SpriteEditorUI::SetAtlas(Ptr<ATexture> _Atlas)
{
	// 같은 아틀라스를 다시 선택하면 작업 중인 영역을 유지한다
	if (m_Atlas == _Atlas)
		return;

	m_Atlas = _Atlas;
	m_AtlasName.clear();
	m_Message.clear();
	m_Offset = Vec2(0.f, 0.f);
	m_BackgroundSize = Vec2(0.f, 0.f);
	for (int i = 0; i < 2; ++i)
	{
		m_LeftTop[i] = 0;
		m_Slice[i] = 0;
	}

	if (nullptr == m_Atlas.Get())
		return;

	const wstring strPath = m_Atlas->GetPath();
	const int iSize = WideCharToMultiByte(CP_UTF8, 0, strPath.data(), (int)strPath.size(), nullptr, 0, nullptr, nullptr);
	m_AtlasName.resize(iSize);
	if (0 < iSize)
		WideCharToMultiByte(CP_UTF8, 0, strPath.data(), (int)strPath.size(), &m_AtlasName[0], iSize, nullptr, nullptr);

	// 같은 아틀라스를 쓰는 기존 스프라이트의 Offset, BackgroundSize 를 그대로 사용한다
	for (auto& pair : AssetMgr::GetInst()->m_Asset[(UINT)ASSET_TYPE::SPRITE])
	{
		ASprite* pSprite = static_cast<ASprite*>(pair.second.Get());
		if (pSprite->GetAtlas() == m_Atlas)
		{
			m_Offset = pSprite->GetOffset();
			m_BackgroundSize = pSprite->GetBackgroundSize();
			break;
		}
	}
}

void SpriteEditorUI::ClampSelection()
{
	// 선택 영역이 텍스처 밖으로 나가지 않게 한다
	const int Size[2] = { (int)m_Atlas->GetWidth(), (int)m_Atlas->GetHeight() };
	for (int i = 0; i < 2; ++i)
	{
		m_LeftTop[i] = max(0, min(m_LeftTop[i], Size[i] - 1));
		m_Slice[i] = max(0, min(m_Slice[i], Size[i] - m_LeftTop[i]));
	}
}

void SpriteEditorUI::Tick_UI()
{
	if (nullptr == m_Atlas.Get() || nullptr == m_Atlas->GetSRV().Get())
	{
		ImGui::TextDisabled("Select a texture in Content");
		return;
	}

	ImGui::TextUnformatted(m_AtlasName.c_str());
	ImGui::Text("%d x %d", (int)m_Atlas->GetWidth(), (int)m_Atlas->GetHeight());

	// 드래그로 고른 영역을 픽셀 단위로 조정할 수 있다
	bool bChanged = ImGui::InputInt2("LeftTop", m_LeftTop);
	bChanged |= ImGui::InputInt2("Slice", m_Slice);
	if (bChanged)
	{
		ClampSelection();
		m_Message.clear();
	}

	ImGui::TextDisabled("Offset %.0f, %.0f / Background %.0f, %.0f",
		m_Offset.x, m_Offset.y, m_BackgroundSize.x, m_BackgroundSize.y);

	if (ImGui::InputText("Name", m_SpriteName, sizeof(m_SpriteName)))
		m_Message.clear();

	const bool bEnable = 0 < m_Slice[0] && 0 < m_Slice[1] && 0 != m_SpriteName[0];
	ImGui::BeginDisabled(!bEnable);
	if (ImGui::Button("Save"))
		SaveSprite();
	ImGui::EndDisabled();

	if (!m_Message.empty())
	{
		ImGui::SameLine();
		ImGui::TextUnformatted(m_Message.c_str());
	}

	ImGui::Separator();

	Tick_Atlas();
}

void SpriteEditorUI::Tick_Atlas()
{
	const float fWidth = m_Atlas->GetWidth();
	const float fHeight = m_Atlas->GetHeight();
	const ImVec2 vRegion = ImGui::GetContentRegionAvail();
	if (vRegion.x < 1.f || vRegion.y < 1.f || fWidth <= 0.f || fHeight <= 0.f)
		return;

	// 가로, 세로 중 더 많이 줄여야 하는 쪽에 맞춰서, 비율을 유지한 채 창 안에 모두 들어오게 한다
	const float fRatio = min(vRegion.x / fWidth, vRegion.y / fHeight);
	const ImVec2 vPos = ImGui::GetCursorScreenPos();
	const ImVec2 vSize = ImVec2(fWidth * fRatio, fHeight * fRatio);

	// 이미지 위에서 드래그할 때 창이 함께 움직이지 않도록, 버튼으로 마우스 입력을 받는다
	ImGui::InvisibleButton("##Atlas", vSize);

	// 화면 좌표를 원본 텍스처의 픽셀 좌표로 변환
	const ImVec2 vMouse = ImGui::GetMousePos();
	const ImVec2 vPixel = ImVec2(max(0.f, min((vMouse.x - vPos.x) / fRatio, fWidth))
		, max(0.f, min((vMouse.y - vPos.y) / fRatio, fHeight)));

	if (ImGui::IsItemActivated())
	{
		// 클릭한 위치가 LeftTop 이 된다
		m_DragStart = vPixel;
		m_LeftTop[0] = (int)vPixel.x;
		m_LeftTop[1] = (int)vPixel.y;
		m_Slice[0] = 0;
		m_Slice[1] = 0;
		ClampSelection();
		m_Message.clear();
	}
	else if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
	{
		// 어느 방향으로 끌어도 작은 쪽이 LeftTop 이 되고, 걸쳐 있는 픽셀은 모두 포함한다
		m_LeftTop[0] = (int)floorf(min(m_DragStart.x, vPixel.x));
		m_LeftTop[1] = (int)floorf(min(m_DragStart.y, vPixel.y));
		m_Slice[0] = (int)ceilf(max(m_DragStart.x, vPixel.x)) - m_LeftTop[0];
		m_Slice[1] = (int)ceilf(max(m_DragStart.y, vPixel.y)) - m_LeftTop[1];
		ClampSelection();
	}

	ImDrawList* pDrawList = ImGui::GetWindowDrawList();
	pDrawList->AddImage((ImTextureID)m_Atlas->GetSRV().Get(), vPos, ImVec2(vPos.x + vSize.x, vPos.y + vSize.y));

	if (0 < m_Slice[0] && 0 < m_Slice[1])
	{
		const ImVec2 vMin = ImVec2(vPos.x + m_LeftTop[0] * fRatio, vPos.y + m_LeftTop[1] * fRatio);
		const ImVec2 vMax = ImVec2(vMin.x + m_Slice[0] * fRatio, vMin.y + m_Slice[1] * fRatio);
		pDrawList->AddRect(vMin, vMax, IM_COL32(255, 255, 0, 255));
	}
}

void SpriteEditorUI::SaveSprite()
{
	wchar_t szName[128] = {};
	if (0 == MultiByteToWideChar(CP_UTF8, 0, m_SpriteName, -1, szName, 128))
	{
		m_Message = "Invalid name";
		return;
	}

	// 폴더 구분자 등 파일 이름에 쓸 수 없는 문자는 막는다
	const wstring strName = szName;
	if (strName.empty() || wstring::npos != strName.find_first_of(L"\\/:*?\"<>|")
		|| wstring::npos != strName.find(L"..") || L' ' == strName.front())
	{
		m_Message = "Invalid name";
		return;
	}

	// 기존 스프라이트는 플립북 등에서 사용 중일 수 있으므로 덮어쓰지 않는다
	const wstring strPath = L"\\Sprite\\" + strName + L".sprite";
	const wstring strFullPath = wstring(CONTENT_PATH) + strPath;
	if (nullptr != FIND(ASprite, strPath).Get()
		|| INVALID_FILE_ATTRIBUTES != GetFileAttributesW(strFullPath.c_str())
		|| INVALID_FILE_ATTRIBUTES != GetFileAttributesW((strFullPath + L".meta").c_str()))
	{
		m_Message = "Name already exists";
		return;
	}

	Ptr<ASprite> pSprite = new ASprite;
	pSprite->SetName(strName);
	pSprite->SetAtlas(m_Atlas);
	pSprite->SetLeftTop(Vec2((float)m_LeftTop[0], (float)m_LeftTop[1]));
	pSprite->SetSlice(Vec2((float)m_Slice[0], (float)m_Slice[1]));
	pSprite->SetOffset(m_Offset);
	pSprite->SetBackgroundSize(m_BackgroundSize);

	if (FAILED(pSprite->Save(strPath)))
	{
		m_Message = "Save failed";
		return;
	}

	// 다시 실행하지 않아도 바로 사용할 수 있게 등록하고, Content 목록에도 추가한다
	AssetMgr::GetInst()->AddAsset(strPath, pSprite.Get());

	Content* pContent = dynamic_cast<Content*>(ImGuiMgr::GetInst()->FindUI("Content"));
	if (nullptr != pContent)
		pContent->AddEntry(strPath, ASSET_TYPE::SPRITE);

	m_Message = "Saved";
}
