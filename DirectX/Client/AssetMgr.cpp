#include "pch.h"
#include "AssetMgr.h"

#include "assets.h"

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
	CreateEnginMaterial();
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

	UINT arrDebugIdx[] = { 0, 1, 2, 3, 0 };
	pMesh = new AMesh;
	pMesh->Create(vecVtx.data(), vecVtx.size(), arrDebugIdx, 5);
	AddAsset(L"DebugRectMesh", pMesh.Get());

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

	vecIdx.clear();
	for (UINT i = 1; i <= (UINT)PolyCount; ++i)
		vecIdx.push_back(i);
	vecIdx.push_back(1);

	pMesh = new AMesh;
	pMesh->Create(vecVtx.data(), vecVtx.size(), vecIdx.data(), vecIdx.size());
	AddAsset(L"DebugCircleMesh", pMesh.Get());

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

	// Std2DShader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\std2d.fx", "VS_Std2D");
	pShader->CreatePixelShader(L"\\Shader\\std2d.fx", "PS_Std2D");
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	AddAsset(L"Std2DShader", pShader.Get());

	// DebugRendering Shader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\std2d.fx", "VS_Std2D");
	pShader->CreatePixelShader(L"\\Shader\\std2d.fx", "PS_DebugRect");
	pShader->SetTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
	pShader->SetBSType(BS_TYPE::ALPHABLEND);
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetDSType(DS_TYPE::NO_TEST_NO_WRITE);
	AddAsset(L"DebugRectShader", pShader.Get());

	// Test2Shader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\std2d.fx", "VS_Std2D");
	pShader->CreatePixelShader(L"\\Shader\\std2d.fx", "PS_Std2D");
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetBSType(BS_TYPE::ALPHABLEND);
	AddAsset(L"Std2DAlphaBlendShader", pShader.Get());

	// Sprite2Shader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\sprite2d.fx", "VS_Sprite2D");
	pShader->CreatePixelShader(L"\\Shader\\sprite2d.fx", "PS_Sprite2D");
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	AddAsset(L"Sprite2DShader", pShader.Get());

	// TileMapShader
	pShader = new AGraphicShader;
	pShader->CreateVertexShader(L"\\Shader\\tilemap.fx", "VS_TileMap");
	pShader->CreatePixelShader(L"\\Shader\\tilemap.fx", "PS_TileMap");
	pShader->SetRSType(RS_TYPE::CULL_NONE);
	AddAsset(L"TileMapShader", pShader.Get());
}

void AssetMgr::CreateEnginTexture()
{
	// Tile Atlas
	Ptr<ATexture> pTileTex = Load<ATexture>(L"\\Texture\\TILE.bmp");
	const UINT iTileSize = 64;
	const UINT iTileCols = (UINT)pTileTex->GetWidth() / iTileSize;
	const UINT iTileRows = (UINT)pTileTex->GetHeight() / iTileSize;
	const Vec2 vTileSlice((float)iTileSize, (float)iTileSize);

	for (UINT i = 0; i < iTileRows * iTileCols; ++i)
	{
		UINT iCol = i % iTileCols;
		UINT iRow = i / iTileCols;
		wstring strName = L"TileSprite_" + to_wstring(i);

		Ptr<ASprite> pSprite = new ASprite;
		pSprite->SetName(strName);
		pSprite->SetAtlas(pTileTex);
		pSprite->SetLeftTop(Vec2(iCol * vTileSlice.x, iRow * vTileSlice.y));
		pSprite->SetSlice(vTileSlice);
		pSprite->SetBackgroundSize(vTileSlice);

		AddAsset(L"\\Sprite\\" + strName + L".sprite", pSprite.Get());
	}

	Ptr<ATexture> pMissileTex = Load<ATexture>(L"\\Texture\\missile.png");
	Ptr<ASprite> pMissileSprite = new ASprite;
	pMissileSprite->SetAtlas(pMissileTex);
	pMissileSprite->SetLeftTop(Vec2(0.f, 0.f));
	pMissileSprite->SetSlice(Vec2((float)pMissileTex->GetWidth(), (float)pMissileTex->GetHeight()));
	AddAsset(L"\\Sprite\\Missile.sprite", pMissileSprite.Get());

	// Missile Explosion
	Ptr<ATexture> pExplosionTex = Load<ATexture>(L"\\Texture\\MissileExplosion.png");
	Ptr<AFlipbook> pExplosion = new AFlipbook;
	const Vec2 vExplosionSlice(300.f, 300.f);
	const UINT iColCount = 6;
	const UINT iRowCount = 5;

	for (UINT i = 0; i < iRowCount * iColCount; ++i)
	{
		UINT iCol = i % iColCount;
		UINT iRow = i / iColCount;

		Ptr<ASprite> pSprite = new ASprite;
		pSprite->SetAtlas(pExplosionTex);
		pSprite->SetLeftTop(Vec2(iCol * vExplosionSlice.x, iRow * vExplosionSlice.y));
		pSprite->SetSlice(vExplosionSlice);
		pSprite->SetBackgroundSize(vExplosionSlice);

		AddAsset(L"\\Sprite\\MissileExplosion_" + to_wstring(i) + L".sprite", pSprite.Get());
		pExplosion->AddSprite(pSprite);
	}

	AddAsset(L"\\Flipbook\\MissileExplosion.flipbook", pExplosion.Get());

	Ptr<ATexture> pAtlasTex = Load<ATexture>(L"\\Texture\\link.png");
	const Vec2 vSliceSize(120.f, 130.f);

	// 아틀라스의 행 순서와 같아야 한다 (동작 -> 방향)
	const wstring strMotion[] = { L"Idle", L"Move" };
	const wstring strDir[] = { L"S", L"W", L"N", L"E" };
	const UINT iFrameCount[2][4] =
	{
		{ 3, 3, 1, 3 },     // Idle
		{ 10, 10, 10, 10 }  // Move
	};

	for (UINT i = 0; i < 2; ++i)
	{
		for (UINT j = 0; j < 4; ++j)
		{
			UINT iRow = i * 4 + j;
			wstring strName = L"Link_" + strMotion[i] + L"_" + strDir[j];
			wstring strKey = L"\\Sprite\\" + strName + L"_";
			Ptr<AFlipbook> pFlipbook = new AFlipbook;

			for (UINT k = 0; k < iFrameCount[i][j]; ++k)
			{
				Ptr<ASprite> pSprite = new ASprite;
				pSprite->SetAtlas(pAtlasTex);
				pSprite->SetLeftTop(Vec2(k * vSliceSize.x, iRow * vSliceSize.y));
				pSprite->SetSlice(vSliceSize);
				pSprite->SetOffset(Vec2(15.f, 20.f));
				pSprite->SetBackgroundSize(Vec2(300.f, 300.f));

				AddAsset(strKey + to_wstring(k) + L".sprite", pSprite.Get());
				pFlipbook->AddSprite(pSprite);
			}

			AddAsset(L"\\Flipbook\\" + strName + L".flipbook", pFlipbook.Get());
		}
	}
}

void AssetMgr::CreateEnginMaterial()
{
	Ptr<AMaterial> pMtrl = nullptr;

	// Std2D Material 생성
	pMtrl = new AMaterial;
	pMtrl->SetShader(FIND(AGraphicShader, L"Std2DShader"));
	pMtrl->SetDomain(RENDER_DOMAIN::DOMAIN_MASK);
	AddAsset(L"Std2DMtrl", pMtrl.Get());

	pMtrl = new AMaterial;
	pMtrl->SetShader(FIND(AGraphicShader, L"DebugRectShader"));
	pMtrl->SetDomain(RENDER_DOMAIN::DOMAIN_OPAQUE);
	AddAsset(L"DebugRectMtrl", pMtrl.Get());

	// Test Material 생성
	pMtrl = new AMaterial;
	pMtrl->SetShader(FIND(AGraphicShader, L"Std2DAlphaBlendShader"));
	pMtrl->SetDomain(RENDER_DOMAIN::DOMAIN_TRANSPARENT);
	AddAsset(L"Std2DAlphaBlendMaterial", pMtrl.Get());


	// SpriteRender 전용 재질
	pMtrl = new AMaterial;
	pMtrl->SetShader(FIND(AGraphicShader, L"Sprite2DShader"));
	pMtrl->SetDomain(RENDER_DOMAIN::DOMAIN_MASK);
	AddAsset(L"Sprite2DMtrl", pMtrl.Get());

	// TileRender 전용 재질
	pMtrl = new AMaterial;
	pMtrl->SetShader(FIND(AGraphicShader, L"TileMapShader"));
	pMtrl->SetDomain(RENDER_DOMAIN::DOMAIN_MASK);
	AddAsset(L"TileMapMtrl", pMtrl.Get());
}
