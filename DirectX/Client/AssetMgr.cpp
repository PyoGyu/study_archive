#include "pch.h"
#include "AssetMgr.h"

#include "AMesh.h"
#include "AGraphicShader.h"

AssetMgr::AssetMgr()
{

}

AssetMgr::~AssetMgr()
{

}

void AssetMgr::Init()
{
	CreateEnginMesh();
	CreateEnginGraphicShader();
}

void AssetMgr::CreateEnginMesh()
{
	vector<Vtx> vecVtx;
	vector<UINT> vecIdx;

	Vtx v;
	Ptr<AMesh> pMesh;

	v.vPos = Vec3(0.f, 0.5f, 0.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(0.5f, -0.5f, 0.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(-0.5f, -0.5f, 0.f);
	vecVtx.push_back(v);

	vecIdx.push_back(0);
	vecIdx.push_back(1);
	vecIdx.push_back(2);

	// 삼각형 매쉬 생성
	pMesh = new AMesh;
	pMesh->Create(vecVtx.data(), vecVtx.size(), vecIdx.data(), vecIdx.size());

	// 에셋매니저에 등록
	AddAsset(L"TripMesh", pMesh.Get());

	vecVtx.clear();
	vecIdx.clear();

	v.vPos = Vec3(-0.5f, 0.5f, 0.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(0.5f, 0.5f, 0.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(0.5f, -0.5f, 0.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(-0.5f, -0.5f, 0.f);
	vecVtx.push_back(v);

	vecIdx.push_back(0); vecIdx.push_back(1); vecIdx.push_back(2);
	vecIdx.push_back(0); vecIdx.push_back(2); vecIdx.push_back(3);

	// 사각형 메쉬 생성
	pMesh = new AMesh;
	pMesh->Create(vecVtx.data(), vecVtx.size(), vecIdx.data(), vecIdx.size());

	// 에셋매니저에 등록
	AddAsset(L"RectMesh", pMesh.Get());
}

void AssetMgr::CreateEnginGraphicShader()
{
	// VertexShader 만들기
	// HLSL 로 작성된 VertexShader 함수가 있는 파일의 경로를 찾아낸다. 
	wchar_t szPath[255] = {};
	GetCurrentDirectory(255, szPath);
	wcscat_s(szPath, L"\\std2d.fx");

	Ptr<AGraphicShader> pShader = nullptr;

	// Test1Shader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(szPath, "VS_Test");
	pShader->CreatePixelShader(szPath, "PS_Test");
	AddAsset(L"Test1Shader", pShader.Get());

	// Test2Shader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(szPath, "VS_Test");
	pShader->CreatePixelShader(szPath, "PS_Test2");
	//g_Shader2->SetTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
	AddAsset(L"Test2Shader", pShader.Get());	
}

void AssetMgr::AddAsset(const wstring& _Key, Ptr<Asset> _Asset)
{
	// 어떤 에셋인지 확인
	ASSET_TYPE Type = _Asset->GetType();

	// 에셋 타입에 맞는 맵에 추가
	m_Asset[(UINT)Type].insert(std::make_pair(_Key, _Asset));

	// 에셋이 자신의 키값을 알도록 함
	_Asset->SetKey(_Key);

}

Ptr<Asset> AssetMgr::FindAsset(ASSET_TYPE _Type, const wstring& _Key)
{
	map<wstring, Ptr<Asset>>::iterator iter = m_Asset[(UINT)_Type].find(_Key);

	if (iter == m_Asset[(UINT)_Type].end())
	{
		return nullptr;
	}

	return iter->second;
}
