#pragma once
#include "AssetMgr.h"
#include <cstdio>
#include <direct.h>
#include <type_traits>

// Content-relative paths. Keep the original file until all writes succeed.
class AssetFile
{
private:
	FILE* m_File;
	bool m_Writing;
	wstring m_Path;
	wstring m_Temp;
	UINT64 m_Remaining;
	UINT m_Format;
	GUID m_AssetGUID;

public:
	AssetFile(const wstring& _Path, bool _Writing)
		: m_File(nullptr)
		, m_Writing(_Writing)
		, m_Remaining(0)
		, m_Format(0x3353414B) // KAS3
		, m_AssetGUID{}
	{
		if (_Path.empty() || _Path.find(L"..") != wstring::npos ||
			_Path.find(L':') != wstring::npos || _Path.find(L'\0') != wstring::npos)
			return;

		m_Path = CONTENT_PATH;
		if (_Path[0] != L'\\' && _Path[0] != L'/')
			m_Path += L"\\";
		m_Path += _Path;
		if (_Writing)
		{
			for (size_t i = wcslen(CONTENT_PATH); i < m_Path.size(); ++i)
				if (m_Path[i] == L'\\' || m_Path[i] == L'/')
					_wmkdir(m_Path.substr(0, i).c_str());

			wchar_t temp[MAX_PATH] = {};
			wstring dir = m_Path.substr(0, m_Path.find_last_of(L"\\/"));
			if (!GetTempFileNameW(dir.c_str(), L"ast", 0, temp))
				return;
			m_Temp = temp;
			_wfopen_s(&m_File, temp, L"wb");
		}
		else if (0 == _wfopen_s(&m_File, m_Path.c_str(), L"rb"))
		{
			if (_fseeki64(m_File, 0, SEEK_END) != 0)
				return;
			auto size = _ftelli64(m_File);
			if (size >= 0 && 0 == _fseeki64(m_File, 0, SEEK_SET))
				m_Remaining = size;
		}
	}

	AssetFile(const AssetFile&) = delete;
	AssetFile& operator=(const AssetFile&) = delete;

	~AssetFile()
	{
		if (m_File)
			fclose(m_File);
		if (!m_Temp.empty())
			_wremove(m_Temp.c_str());
	}

	bool HasGUID() const { return m_Format != 0x3153414B; }
	GUID AssetGUID() const { return m_AssetGUID; }
	bool Writing() const { return m_Writing; }
	UINT64 Remaining() const { return m_Remaining; }

	bool Finish()
	{
		if (!m_File)
			return false;
		int result = fclose(m_File);
		m_File = nullptr;
		if (result != 0)
			return false;
		if (!m_Writing)
			return m_Remaining == 0;
		if (!MoveFileExW(m_Temp.c_str(), m_Path.c_str(), MOVEFILE_REPLACE_EXISTING))
			return false;
		m_Temp.clear();
		return true;
	}

	bool FinishAsset(const Asset& _Asset, const wstring& _Path)
	{
		GUID id = {};
		int meta = Asset::ReadMeta(_Path, id);
		if (FAILED(meta) || (meta == S_OK && !IsEqualGUID(id, _Asset.GetGUID())))
			return false;
		if (!Finish())
			return false;
		return meta == S_OK || SUCCEEDED(_Asset.SaveMeta(_Path));
	}

	bool Bytes(void* _Data, size_t _Size)
	{
		if (!m_File)
			return false;
		if (!_Size)
			return true;
		if (m_Writing)
			return fwrite(_Data, 1, _Size, m_File) == _Size;
		if (_Size > m_Remaining || fread(_Data, 1, _Size, m_File) != _Size)
			return false;
		m_Remaining -= _Size;
		return true;
	}

	template<typename T>
	bool Value(T& _Value)
	{
		static_assert(std::is_trivially_copyable<T>::value && !std::is_pointer<T>::value,
			"Only fixed-layout data can be copied directly");
		return Bytes(&_Value, sizeof(T));
	}

	bool String(wstring& _Text)
	{
		if (m_Writing && _Text.size() > 32767)
			return false;
		UINT length = (UINT)_Text.size();
		if (!Value(length) || length > 32767)
			return false;
		if (!m_Writing)
			_Text.resize(length);
		return !length || Bytes(&_Text[0], sizeof(wchar_t) * length);
	}

	bool Header(const Asset& _Asset, wstring& _Name)
	{
		UINT type = (UINT)_Asset.GetType();
		if (!Value(m_Format) || (m_Format != 0x3153414B && m_Format != 0x3253414B && m_Format != 0x3353414B)
			|| !Value(type) || type != (UINT)_Asset.GetType() || !String(_Name))
			return false;

		m_AssetGUID = _Asset.GetGUID();
		return m_Format == 0x3153414B || (Value(m_AssetGUID) && !IsEqualGUID(m_AssetGUID, GUID_NULL));
	}

	// Commit the ID only after all asset data has loaded successfully.
	void RestoreGUID(Asset& _Asset) const
	{
		_Asset.m_GUID = m_AssetGUID;
	}

	bool EntityGUID(Entity& _Entity)
	{
		if (m_Format == 0x3153414B)
			return true;

		return Value(_Entity.m_GUID) && !IsEqualGUID(_Entity.m_GUID, GUID_NULL);
	}

	template<typename T>
	bool Reference(Ptr<T>& _Asset)
	{
		if (m_Format == 0x3353414B)
		{
			GUID id = GUID_NULL;
			if (m_Writing && _Asset.Get())
			{
				id = _Asset->GetGUID();
				if (_Asset->GetPath().empty())
				{
					wstring key = _Asset->GetKey();
					if (key.empty() || FAILED(_Asset->SaveMeta(key)))
						return false;
				}
			}
			if (!Value(id))
				return false;
			if (m_Writing)
				return true;

			if (IsEqualGUID(id, GUID_NULL))
			{
				_Asset = nullptr;
				return true;
			}

			Ptr<Asset> asset = AssetMgr::GetInst()->FindByGUID(id);
			T* typed = dynamic_cast<T*>(asset.Get());
			if (!typed)
				return false;
			_Asset = typed;
			return true;
		}

		// KAS1 and KAS2 stored references as key/path pairs.
		wstring key, path;
		if (!String(key) || !String(path))
			return false;

		if (key.empty() && path.empty())
		{
			_Asset = nullptr;
			return true;
		}

		Ptr<T> pAsset = nullptr;
		if (!key.empty())
			pAsset = AssetMgr::GetInst()->Find<T>(key);
		if (!pAsset.Get() && !std::is_same<T, AGraphicShader>::value)
			pAsset = AssetMgr::GetInst()->Load<T>(path.empty() ? key : path);
		if (!pAsset.Get())
			return false;
		_Asset = pAsset;
		return true;
	}

	template<typename T>
	bool References(vector<Ptr<T>>& _Assets)
	{
		UINT count = (UINT)_Assets.size();
		size_t stride = m_Format == 0x3353414B ? sizeof(GUID) : 2 * sizeof(UINT);
		if (!Value(count) || (!m_Writing && count > m_Remaining / stride))
			return false;
		if (!m_Writing)
			_Assets.resize(count);
		for (auto& asset : _Assets)
			if (!Reference(asset))
				return false;
		return true;
	}
};
