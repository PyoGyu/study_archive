#include "pch.h"
#include "Content.h"

#include "AssetMgr.h"
#include "ImGuiMgr.h"
#include "SpriteEditorUI.h"

static ASSET_TYPE GetContentType(const wstring& _Path)
{
	size_t pos = _Path.find_last_of(L'.');
	if (pos == wstring::npos)
		return ASSET_TYPE::END;

	const wchar_t* ext = _Path.c_str() + pos;
	const wchar_t* images[] = { L".png", L".bmp", L".jpg", L".jpeg", L".dds",
		L".tga", L".tif", L".tiff", L".gif", L".ico" };
	for (const wchar_t* image : images)
		if (!_wcsicmp(ext, image))
			return ASSET_TYPE::TEXTURE;

	if (!_wcsicmp(ext, L".mesh")) return ASSET_TYPE::MESH;
	if (!_wcsicmp(ext, L".sprite")) return ASSET_TYPE::SPRITE;
	if (!_wcsicmp(ext, L".flipbook")) return ASSET_TYPE::FLIPBOOK;
	if (!_wcsicmp(ext, L".tilemap")) return ASSET_TYPE::TILEMAP;
	if (!_wcsicmp(ext, L".mtrl") || !_wcsicmp(ext, L".material")) return ASSET_TYPE::MATERIAL;
	if (!_wcsicmp(ext, L".level") || !_wcsicmp(ext, L".lv")) return ASSET_TYPE::LEVEL;
	if (!_wcsicmp(ext, L".fx") && AssetMgr::GetInst()->Find<AGraphicShader>(_Path).Get())
		return ASSET_TYPE::GRAPHICSHADER;

	return ASSET_TYPE::END;
}

static string ContentLabel(const wstring& _Path)
{
	int length = WideCharToMultiByte(CP_UTF8, 0, _Path.data(), (int)_Path.size(), nullptr, 0, nullptr, nullptr);
	string label(length, '\0');
	if (length)
		WideCharToMultiByte(CP_UTF8, 0, _Path.data(), (int)_Path.size(), &label[0], length, nullptr, nullptr);
	return label;
}

static string ContentExt(const wstring& _Path)
{
	size_t pos = _Path.find_last_of(L'.');
	if (pos == wstring::npos)
		return "";

	string ext = ContentLabel(_Path.substr(pos + 1));
	for (char& ch : ext)
		if ('A' <= ch && ch <= 'Z')
			ch += 'a' - 'A';
	return ext;
}

// 이미지 확장자를 한 번에 모아 보는 필터
static const char* TEXTURE_FILTER = "texture";

Content::Content()
	: EditorUI("Content")
	, m_Selected(-1)
{
	ScanFolder(L"");
	LoadAssets();
}

Content::~Content()
{}

void Content::ScanFolder(const wstring& _Folder)
{
	WIN32_FIND_DATAW data = {};
	wstring search = wstring(CONTENT_PATH) + _Folder + L"\\*";
	HANDLE handle = FindFirstFileW(search.c_str(), &data);
	if (handle == INVALID_HANDLE_VALUE)
		return;

	do
	{
		if (!wcscmp(data.cFileName, L".") || !wcscmp(data.cFileName, L"..")
			|| (data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT))
			continue;

		wstring path = _Folder + L"\\" + data.cFileName;
		if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			ScanFolder(path);
			continue;
		}

		ASSET_TYPE type = GetContentType(path);
		if (type != ASSET_TYPE::END)
		{
			m_vecEntry.push_back({ path, ContentLabel(path), type, false, ContentExt(path) });
			AddFilter(m_vecEntry.back());
		}
	} while (FindNextFileW(handle, &data));

	FindClose(handle);
}

void Content::LoadAssets()
{
	// Resolve dependencies before loading the files that reference them.
	const ASSET_TYPE order[] = {
		ASSET_TYPE::GRAPHICSHADER, ASSET_TYPE::TEXTURE, ASSET_TYPE::MESH,
		ASSET_TYPE::SPRITE, ASSET_TYPE::MATERIAL, ASSET_TYPE::FLIPBOOK,
		ASSET_TYPE::TILEMAP, ASSET_TYPE::LEVEL
	};

	AssetMgr* mgr = AssetMgr::GetInst();
	for (ASSET_TYPE type : order)
	{
		for (tEntry& entry : m_vecEntry)
		{
			if (entry.Type != type)
				continue;
			Ptr<Asset> asset = mgr->PrepareContentAsset(type, entry.Path);
			entry.Loaded = mgr->LoadContentAsset(asset, entry.Path);
			if (!entry.Loaded)
				OutputDebugStringW((L"Content load failed: " + entry.Path + L"\n").c_str());
		}
	}
}

void Content::AddEntry(const wstring& _Path, ASSET_TYPE _Type)
{
	// 같은 타입끼리 이름 순서가 유지되는 자리를 찾는다
	size_t idx = m_vecEntry.size();
	for (size_t i = 0; i < m_vecEntry.size(); ++i)
	{
		if (_Type != m_vecEntry[i].Type)
			continue;

		idx = i + 1;
		if (_wcsicmp(_Path.c_str(), m_vecEntry[i].Path.c_str()) < 0)
		{
			idx = i;
			break;
		}
	}

	m_vecEntry.insert(m_vecEntry.begin() + idx, { _Path, ContentLabel(_Path), _Type, true, ContentExt(_Path) });
	AddFilter(m_vecEntry[idx]);

	// 앞쪽에 추가되면 선택한 항목이 한 칸 밀린다
	if ((int)idx <= m_Selected)
		++m_Selected;
}

void Content::SelectEntry(int _Idx)
{
	m_Selected = _Idx;

	// 텍스처를 선택하면 SpriteEditor 에서 보여준다
	const tEntry& entry = m_vecEntry[_Idx];
	if (ASSET_TYPE::TEXTURE != entry.Type)
		return;

	SpriteEditorUI* pEditor = dynamic_cast<SpriteEditorUI*>(ImGuiMgr::GetInst()->FindUI("SpriteEditor"));
	if (nullptr == pEditor)
		return;

	pEditor->SetAtlas(FIND(ATexture, entry.Path));
	pEditor->Focus();
}

void Content::AddFilter(const tEntry& _Entry)
{
	// 전체와 텍스처 버튼 뒤에, 처음 나온 확장자를 이름 순서로 추가한다
	if (m_vecFilter.empty())
	{
		m_vecFilter.push_back("");
		m_vecFilter.push_back(TEXTURE_FILTER);
	}

	// 이미지는 텍스처 버튼으로 모아 보므로 확장자 버튼을 만들지 않는다
	if (ASSET_TYPE::TEXTURE == _Entry.Type)
		return;

	size_t idx = 2;
	while (idx < m_vecFilter.size() && m_vecFilter[idx] < _Entry.Ext)
		++idx;

	if (idx == m_vecFilter.size() || m_vecFilter[idx] != _Entry.Ext)
		m_vecFilter.insert(m_vecFilter.begin() + idx, _Entry.Ext);
}

bool Content::IsVisible(const tEntry& _Entry) const
{
	if (m_Filter.empty())
		return true;

	if (m_Filter == TEXTURE_FILTER)
		return ASSET_TYPE::TEXTURE == _Entry.Type;

	return m_Filter == _Entry.Ext;
}

void Content::Tick_Filter()
{
	UINT iCount = 0;
	for (const tEntry& entry : m_vecEntry)
	{
		if (IsVisible(entry))
			++iCount;
	}

	const ImGuiStyle& style = ImGui::GetStyle();
	const float fRight = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;

	ImGui::AlignTextToFramePadding();
	ImGui::Text("Assets: %u", iCount);

	// 개수의 자릿수가 바뀌어도 버튼이 움직이지 않게 자리를 고정한다
	ImGui::SameLine(ImGui::CalcTextSize("Assets: 00000").x + style.WindowPadding.x + style.ItemSpacing.x);

	for (size_t i = 0; i < m_vecFilter.size(); ++i)
	{
		const string& strFilter = m_vecFilter[i];
		const char* pLabel = strFilter.empty() ? "All" : strFilter.c_str();

		// 창 너비를 넘어가면 다음 줄에 배치한다
		if (0 < i)
		{
			const float fWidth = ImGui::CalcTextSize(pLabel).x + style.FramePadding.x * 2.f;
			if (ImGui::GetItemRectMax().x + style.ItemSpacing.x + fWidth <= fRight)
				ImGui::SameLine();
		}

		// 선택한 필터는 눌린 색으로 표시한다
		const bool bSelected = m_Filter == strFilter;
		if (bSelected)
			ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));

		if (ImGui::Button(pLabel))
			m_Filter = strFilter;

		if (bSelected)
			ImGui::PopStyleColor();
	}
}

void Content::Tick_UI()
{
	Tick_Filter();
	ImGui::Separator();
	for (int i = 0; i < (int)m_vecEntry.size(); ++i)
	{
		const tEntry& entry = m_vecEntry[i];
		if (!IsVisible(entry))
			continue;

		if (entry.Loaded)
		{
			if (ImGui::Selectable(entry.Label.c_str(), i == m_Selected))
				SelectEntry(i);
		}
		else
			ImGui::TextColored(ImVec4(1.f, 0.4f, 0.3f, 1.f), "[Failed] %s", entry.Label.c_str());
	}
}
