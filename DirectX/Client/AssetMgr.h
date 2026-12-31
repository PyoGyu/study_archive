#pragma once

#include "assets.h"

class AssetMgr
{
	SINGLE(AssetMgr);

	struct GUIDLess
	{
		bool operator()(const GUID& _Left, const GUID& _Right) const
		{
			return memcmp(&_Left, &_Right, sizeof(GUID)) < 0;
		}
	};

	struct PathLess
	{
		bool operator()(const wstring& _Left, const wstring& _Right) const
		{
			return _wcsicmp(_Left.c_str(), _Right.c_str()) < 0;
		}
	};

	map<GUID, Asset*, GUIDLess> m_mapGUID;
	map<wstring, wstring, PathLess> m_Aliases;
public:
	map<wstring, Ptr<Asset>, PathLess> m_Asset[(UINT)ASSET_TYPE::END]; // 에셋을 종류별로 나누어서 map 에 저장	

public:
	// 초기 기본 에셋을 메모리에 생성
	void Init();
	void CreateEngineGraphicShader();
	int SaveEngineAssets();

private:
	void AddShader(const wstring& _Key, const wstring& _Path, Ptr<AGraphicShader> _Shader);

public:

	// 에셋을 등록
	void AddAsset(const wstring& _Key, Ptr<Asset> _Asset);

	// 에셋 찾기
	Ptr<Asset> FindAsset(ASSET_TYPE _Type, const wstring& _Key);
	Ptr<Asset> FindByGUID(const GUID& _GUID) const;
	Ptr<Asset> PrepareContentAsset(ASSET_TYPE _Type, const wstring& _Path);
	bool LoadContentAsset(Ptr<Asset> _Asset, const wstring& _Path);

	// 함수 템플릿, 특정 에셋을 찾는 함수 템플릿 제작
	template<typename T>
	Ptr<T> Find(const wstring& _Key);

	template<typename T>
	Ptr<T> Load(const wstring& _RelativePath);
};



template<typename T>
Ptr<T> AssetMgr::Find(const wstring& _Key)
{
	// RTTI
	const type_info& info = typeid(T);

	ASSET_TYPE type = ASSET_TYPE::END;

	if (info.hash_code() == typeid(AMesh).hash_code())
		type = ASSET_TYPE::MESH;
	else if (info.hash_code() == typeid(AGraphicShader).hash_code())
		type = ASSET_TYPE::GRAPHICSHADER;
	else if (info.hash_code() == typeid(ATexture).hash_code())
		type = ASSET_TYPE::TEXTURE;
	else if (info.hash_code() == typeid(AMaterial).hash_code())
		type = ASSET_TYPE::MATERIAL;
	else if (info.hash_code() == typeid(ASprite).hash_code())
		type = ASSET_TYPE::SPRITE;
	else if (info.hash_code() == typeid(AFlipbook).hash_code())
		type = ASSET_TYPE::FLIPBOOK;
	else if (info.hash_code() == typeid(ATileMap).hash_code())
		type = ASSET_TYPE::TILEMAP;
	else if (info.hash_code() == typeid(ALevel).hash_code())
		type = ASSET_TYPE::LEVEL;

	// T 타입이 알수없는 타입으로 요청된 경우
	assert(type != ASSET_TYPE::END);

	return static_cast<T*>(FindAsset(type, _Key).Get());
}

template<typename T>
inline Ptr<T> AssetMgr::Load(const wstring& _RelativePath)
{
	Ptr<T> asset = Find<T>(_RelativePath);
	if (asset.Get())
		return asset;

	asset = new T;
	if (!LoadContentAsset(asset.Get(), _RelativePath))
		return nullptr;
	return asset;
}

#define FIND(AssetType, Key) AssetMgr::GetInst()->Find<AssetType>(Key)
#define LOAD(AssetType, Path) AssetMgr::GetInst()->Load<AssetType>(Path)