#include "pch.h"
#include "AssetMgr.h"
#include "AssetFile.h"

#include "assets.h"

AssetMgr::AssetMgr()
{

}

AssetMgr::~AssetMgr()
{

}

void AssetMgr::Init()
{
	CreateEngineGraphicShader();
}


void AssetMgr::AddAsset(const wstring& _Key, Ptr<Asset> _Asset)
{
	if (!_Asset.Get() || _Key.empty())
		return;

	auto& assets = m_Asset[(UINT)_Asset->GetType()];
	if (assets.find(_Key) != assets.end() || m_mapGUID.count(_Asset->GetGUID()))
		return;

	_Asset->SetKey(_Key);
	assets.emplace(_Key, _Asset);
	m_mapGUID.emplace(_Asset->GetGUID(), _Asset.Get());
}

Ptr<Asset> AssetMgr::FindAsset(ASSET_TYPE _Type, const wstring& _Key)
{
	if ((UINT)_Type >= (UINT)ASSET_TYPE::END)
		return nullptr;

	auto& assets = m_Asset[(UINT)_Type];
	auto iter = assets.find(_Key);
	if (iter == assets.end())
	{
		auto alias = m_Aliases.find(_Key);
		if (alias != m_Aliases.end())
			iter = assets.find(alias->second);
		else if (_Type == ASSET_TYPE::MESH)
			iter = assets.find(L"\\Mesh\\" + _Key + L".mesh");
		else if (_Type == ASSET_TYPE::MATERIAL)
			iter = assets.find(L"\\Material\\" + _Key + L".mtrl");
	}
	if (iter == assets.end())
		return nullptr;
	return iter->second;
}

Ptr<Asset> AssetMgr::FindByGUID(const GUID& _GUID) const
{
	auto iter = m_mapGUID.find(_GUID);
	return iter == m_mapGUID.end() ? nullptr : iter->second;
}

void AssetMgr::AddShader(const wstring& _Key, const wstring& _Path, Ptr<AGraphicShader> _Shader)
{
	// A single HLSL source can define several different pipelines.
	m_Aliases[_Key] = _Path;
	GUID id = {};
	if (Asset::ReadMeta(_Path, id) == S_OK && !m_mapGUID.count(id))
		_Shader->m_GUID = id;

	if (FAILED(_Shader->SaveMeta(_Path)))
		OutputDebugStringW((L"Shader metadata error: " + _Path + L"\n").c_str());
	_Shader->SetPath(_Path);
	AddAsset(_Path, _Shader.Get());
}

Ptr<Asset> AssetMgr::PrepareContentAsset(ASSET_TYPE _Type, const wstring& _Path)
{
	Ptr<Asset> asset = FindAsset(_Type, _Path);
	if (!asset.Get())
	{
		switch (_Type)
		{
		case ASSET_TYPE::TEXTURE: asset = new ATexture; break;
		case ASSET_TYPE::MESH: asset = new AMesh; break;
		case ASSET_TYPE::MATERIAL: asset = new AMaterial; break;
		case ASSET_TYPE::SPRITE: asset = new ASprite; break;
		case ASSET_TYPE::FLIPBOOK: asset = new AFlipbook; break;
		case ASSET_TYPE::TILEMAP: asset = new ATileMap; break;
		case ASSET_TYPE::LEVEL: asset = new ALevel; break;
		default: return nullptr;
		}
	}
	return asset;
}

bool AssetMgr::LoadContentAsset(Ptr<Asset> _Asset, const wstring& _Path)
{
	if (!_Asset.Get())
		return false;

	GUID id = _Asset->GetGUID();
	int meta = Asset::ReadMeta(_Path, id);
	if (FAILED(meta))
		return false;

	ASSET_TYPE type = _Asset->GetType();
	if (type != ASSET_TYPE::TEXTURE && type != ASSET_TYPE::GRAPHICSHADER)
	{
		AssetFile header(_Path, false);
		wstring name;
		if (!header.Header(*_Asset.Get(), name))
			return false;
		if (header.HasGUID())
		{
			GUID stored = header.AssetGUID();
			if (meta == S_OK && !IsEqualGUID(stored, id))
				return false;
			id = stored;
		}
	}

	Ptr<Asset> existing = FindByGUID(id);
	if (existing.Get() && existing.Get() != _Asset.Get())
		return false;

	GUID oldID = _Asset->GetGUID();
	if (_Asset->GetPath().empty() && FAILED(_Asset->Load(_Path)))
		return false;

	_Asset->m_GUID = id;
	if (meta == S_FALSE && FAILED(_Asset->SaveMeta(_Path)))
	{
		_Asset->m_GUID = oldID;
		return false;
	}

	_Asset->SetPath(_Path);
	if (_Asset->GetKey().empty())
		AddAsset(_Path, _Asset);
	else
	{
		m_mapGUID.erase(oldID);
		m_mapGUID.emplace(id, _Asset.Get());
	}
	return true;
}


int AssetMgr::SaveEngineAssets()
{
	const ASSET_TYPE types[] = { ASSET_TYPE::MESH, ASSET_TYPE::SPRITE, ASSET_TYPE::FLIPBOOK,
		ASSET_TYPE::TILEMAP, ASSET_TYPE::MATERIAL };

	for (ASSET_TYPE type : types)
	{
		for (auto& entry : m_Asset[(UINT)type])
		{
			const wstring& path = entry.first;
			if (FAILED(entry.second->Save(path)))
				return E_FAIL;
		}
	}
	return S_OK;
}

void AssetMgr::CreateEngineGraphicShader()
{
	Ptr<AGraphicShader> pShader = nullptr;

	// Std2DShader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\std2d.fx", "VS_Std2D");
	pShader->CreatePixelShader(L"\\Shader\\std2d.fx", "PS_Std2D");
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	AddShader(L"Std2DShader", L"\\Shader\\std2d.fx", pShader);

	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\std2d.fx", "VS_Std2D");
	pShader->CreatePixelShader(L"\\Shader\\std2d.fx", "PS_DebugRect");
	pShader->SetTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
	pShader->SetBSType(BS_TYPE::ALPHABLEND);
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetDSType(DS_TYPE::NO_TEST_NO_WRITE);
	AddShader(L"DebugRectShader", L"\\Shader\\DebugRectShader.shader", pShader);

	// Std2DAlphaBlendShader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\std2d.fx", "VS_Std2D");
	pShader->CreatePixelShader(L"\\Shader\\std2d.fx", "PS_Std2D");
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetBSType(BS_TYPE::ALPHABLEND);
	AddShader(L"Std2DAlphaBlendShader", L"\\Shader\\Std2DAlphaBlendShader.shader", pShader);

	// Sprite2DShader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\sprite2d.fx", "VS_Sprite2D");
	pShader->CreatePixelShader(L"\\Shader\\sprite2d.fx", "PS_Sprite2D");
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	AddShader(L"Sprite2DShader", L"\\Shader\\sprite2d.fx", pShader);

	// TileMapShader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\tilemap.fx", "VS_TileMap");
	pShader->CreatePixelShader(L"\\Shader\\tilemap.fx", "PS_TileMap");
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	AddShader(L"TileMapShader", L"\\Shader\\tilemap.fx", pShader);
}
