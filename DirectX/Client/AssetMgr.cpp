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
	CreateEnginTexture();
}

void AssetMgr::CreateEnginMesh()
{
	vector<Vtx> vecVtx;
	vector<UINT> vecIdx;

	Vtx v;
	Ptr<AMesh> pMesh;

	// TriMesh
	{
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
	}

	// RectMesh
	{
	vecVtx.clear();
	vecIdx.clear();

	v.vPos = Vec3(-0.5f, 0.5f, 0.f);
	v.vColor = Vec4(1.f, 0.f, 0.f, 1.f);
	v.vUV = Vec2(0.f, 0.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(0.5f, 0.5f, 0.f);
	v.vColor = Vec4(0.f, 1.f, 0.f, 1.f);
	v.vUV = Vec2(1.f, 0.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(0.5f, -0.5f, 0.f);
	v.vColor = Vec4(0.f, 0.f, 1.f, 1.f);
	v.vUV = Vec2(1.f, 1.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(-0.5f, -0.5f, 0.f);
	v.vColor = Vec4(0.f, 0.f, 0.f, 1.f);
	v.vUV = Vec2(0.f, 1.f);
	vecVtx.push_back(v);

	vecIdx.push_back(0); vecIdx.push_back(1); vecIdx.push_back(2);
	vecIdx.push_back(0); vecIdx.push_back(2); vecIdx.push_back(3);

	// 사각형 메쉬 생성
	pMesh = new AMesh;
	pMesh->Create(vecVtx.data(), vecVtx.size(), vecIdx.data(), vecIdx.size());

	// 에셋매니저에 등록
	AddAsset(L"RectMesh", pMesh.Get());
	}

	// circleMesh
	vecVtx.clear();
	vecIdx.clear();

	// 중심점
	v.vPos = Vec3(0.f, 0.f, 0.f);
	vecVtx.push_back(v);

	float Radius = 0.5f;
	float PolyCount = 5.f;
	float Theta = XM_2PI / PolyCount;
	float Angle = 0.f;	

	// 다각형 개수에 따른 테두리 정점을 지정
	for (UINT i = 0; i < (UINT)PolyCount; ++i)
	{
		v.vPos.x = Radius * cosf(Angle);
		v.vPos.y = Radius * sinf(Angle);
		v.vPos.z = 0.f;

		vecVtx.push_back(v);

		Angle += Theta;
	}

	// 인덱스 지정
	for (UINT i = 0; i < (UINT)PolyCount - 1; ++i)
	{
		vecIdx.push_back(0);
		vecIdx.push_back(i + 2);
		vecIdx.push_back(i + 1);		
	}

	vecIdx.push_back(0);	
	vecIdx.push_back(1);
	vecIdx.push_back((UINT)PolyCount);		

	pMesh = new AMesh;
	pMesh->Create(vecVtx.data(), vecVtx.size(), vecIdx.data(), vecIdx.size());

	// 에셋매니저에 등록
	AddAsset(L"CircleMesh", pMesh.Get());

	// rocket
	{
		vecVtx.clear();
		vecIdx.clear();

		v.vPos = Vec3(-0.3f, 1.f, 0.f);
		vecVtx.push_back(v);

		v.vPos = Vec3(0.f, 1.3f, 0.f);
		vecVtx.push_back(v);

		v.vPos = Vec3(0.3f, 1.f, 0.f);
		vecVtx.push_back(v);

		v.vPos = Vec3(0.3f, 0.f, 0.f);
		vecVtx.push_back(v);

		v.vPos = Vec3(-0.5f, -0.3f, 0.f);
		vecVtx.push_back(v);

		v.vPos = Vec3(0.5f, -0.3f, 0.f);
		vecVtx.push_back(v);

		v.vPos = Vec3(-0.3f, 0.f, 0.f);
		vecVtx.push_back(v);

		vecIdx.push_back(0); vecIdx.push_back(1); vecIdx.push_back(2);
		vecIdx.push_back(0); vecIdx.push_back(2); vecIdx.push_back(3);
		vecIdx.push_back(6); vecIdx.push_back(0); vecIdx.push_back(3);
		vecIdx.push_back(4); vecIdx.push_back(6); vecIdx.push_back(3);
		vecIdx.push_back(4); vecIdx.push_back(3); vecIdx.push_back(5);		

		// 사각형 메쉬 생성
		pMesh = new AMesh;
		pMesh->Create(vecVtx.data(), vecVtx.size(), vecIdx.data(), vecIdx.size());

		// 에셋매니저에 등록
		AddAsset(L"RocketMesh", pMesh.Get());
	}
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

void AssetMgr::CreateEnginGraphicShader()
{
	// VertexShader 만들기
	// HLSL 로 작성된 VertexShader 함수가 있는 파일의 경로를 찾아낸다. 
	/*wchar_t szPath[255] = {};
	GetCurrentDirectory(255, szPath);
	wcscat_s(szPath, L"\\std2d.fx");*/

	Ptr<AGraphicShader> pShader = nullptr;

	// Test1Shader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\std2d.fx", "VS_Test");
	pShader->CreatePixelShader(L"\\Shader\\std2d.fx", "PS_Test");
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	AddAsset(L"Test1Shader", pShader.Get());

	// Test2Shader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\std2d.fx", "VS_Test");
	pShader->CreatePixelShader(L"\\Shader\\std2d.fx", "PS_Test2");
	//pShader->SetTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
	AddAsset(L"Test2Shader", pShader.Get());
}

void AssetMgr::CreateEnginTexture()
{
	Ptr<ATexture> pTexture = nullptr;

	pTexture = new ATexture;
	pTexture->Create(500.f, 500.f, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_DEFAULT);
	AddAsset(L"BlackTexture", pTexture.Get());

}
