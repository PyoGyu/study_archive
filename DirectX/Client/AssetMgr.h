#pragma once
#include "assets.h"

class AssetMgr
{
	SINGLE(AssetMgr);

public:
	// 에셋을 종류별로 나누어서 map에 저장
	map<wstring, Ptr<Asset>> m_Asset[(UINT)ASSET_TYPE::END];
	
public:
	// 초기 기본 
	void Init();
	void CreateEnginMesh();
	void CreateEnginGraphicShader();
	void CreateEnginTexture();
	void CreateEnginMaterial();

	// 에셋을 등록
	void AddAsset(const wstring& _Key, Ptr<Asset> _Asset);

	// 에셋 찾기
	Ptr<Asset> FindAsset(ASSET_TYPE _Type, const wstring& _Key);

	// 함수템플릿, 특정 에셋을 찾는 함수 템플릿 제작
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
	else if(info.hash_code() == typeid(AGraphicShader).hash_code())
		type = ASSET_TYPE::GRAPHICSHADER;
	else if (info.hash_code() == typeid(ATexture).hash_code())
		type = ASSET_TYPE::TEXTURE;
	else if (info.hash_code() == typeid(AMaterial).hash_code())
		type = ASSET_TYPE::MATERIAL;
	else if (info.hash_code() == typeid(ASprite).hash_code())
		type = ASSET_TYPE::SPRITE;
	else if (info.hash_code() == typeid(AFlipbook).hash_code())
		type = ASSET_TYPE::FILPBOOK;

	// T 타입이 알수없는 타입으로 요청된 경우
	assert(type != ASSET_TYPE::END);

	map<wstring, Ptr<Asset>>::iterator iter = m_Asset[(UINT)type].find(_Key);

	if (iter == m_Asset[(UINT)type].end())
	{
		return nullptr;
	}

	return (T*)iter->second.Get();
}

template<typename T>
inline Ptr<T> AssetMgr::Load(const wstring& _RelativePath)
{
	Ptr<Asset> pAsset = Find<T>(_RelativePath).Get();

	// 이미 로딩된 에셋이면, 로딩된 에셋의 주소값을 반환한다.
	if (nullptr != pAsset)
	{
		return (T*)pAsset.Get();
	}

	// 로딩된적없으면 로딩작업을 거치고
	pAsset = new T;
	pAsset->Load(_RelativePath);
	AddAsset(_RelativePath, pAsset.Get()); // 에셋매니저에 등록하고

	return (T*)(pAsset.Get()); // 로딩된 에셋을 반환
}

#define FIND(AssetType, Key) AssetMgr::GetInst()->Find<AssetType>(Key)
#define LOAD(AssetType, Path) AssetMgr::GetInst()->Load<AssetType>(Path)