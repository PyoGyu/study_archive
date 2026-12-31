#include "pch.h"
#include "Content.h"

#include "AssetMgr.h"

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

Content::Content()
	: EditorUI("Content")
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
			m_vecEntry.push_back({ path, ContentLabel(path), type, false });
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

void Content::Tick_UI()
{
	ImGui::Text("Assets: %u", (UINT)m_vecEntry.size());
	ImGui::Separator();
	for (const tEntry& entry : m_vecEntry)
	{
		if (entry.Loaded)
			ImGui::TextUnformatted(entry.Label.c_str());
		else
			ImGui::TextColored(ImVec4(1.f, 0.4f, 0.3f, 1.f), "[Failed] %s", entry.Label.c_str());
	}
}
