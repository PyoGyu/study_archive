#include "pch.h"
#include "Asset.h"
#include "AssetFile.h"

Asset::Asset(ASSET_TYPE _Type) 
	: m_Type(_Type)
{

}

Asset::~Asset()
{

}

int Asset::ReadMeta(const wstring& _RelativePath, GUID& _GUID)
{
	wstring path = _RelativePath + L".meta";
	wstring fullPath = CONTENT_PATH;
	if (path[0] != L'\\' && path[0] != L'/')
		fullPath += L"\\";
	fullPath += path;
	if (GetFileAttributesW(fullPath.c_str()) == INVALID_FILE_ATTRIBUTES)
	{
		DWORD error = GetLastError();
		return error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND ? S_FALSE : E_FAIL;
	}

	AssetFile file(path, false);
	GUID id = {};
	if (!file.Value(id) || !file.Finish() || IsEqualGUID(id, GUID_NULL))
		return E_FAIL;
	_GUID = id;
	return S_OK;
}

int Asset::SaveMeta(const wstring& _RelativePath) const
{
	GUID id = {};
	int result = ReadMeta(_RelativePath, id);
	if (FAILED(result))
		return E_FAIL;
	if (result == S_OK)
		return IsEqualGUID(id, GetGUID()) ? S_OK : E_FAIL;

	id = GetGUID();
	AssetFile file(_RelativePath + L".meta", true);
	return file.Value(id) && file.Finish() ? S_OK : E_FAIL;
}