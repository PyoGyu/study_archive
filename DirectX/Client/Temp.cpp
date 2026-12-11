#include "pch.h"

#include "Device.h"
#include "TimeMgr.h"
#include "KeyMgr.h"

#include "AMesh.h"
#include "AGraphicShader.h"

#include "ConstBuffer.h"

#include "Object.h"
#include "CTransform.h"
#include "CMeshRender.h"

// Object
Ptr<Object> g_Object;

Ptr<Object> g_OtherObj;

// 메쉬 2개 생성
Ptr<AMesh> g_TriMesh;
Ptr<AMesh> g_RectMesh;
Ptr<AMesh> g_RectMesh2;
Ptr<AMesh> g_CircleMesh;

// 쉐이더
Ptr<AGraphicShader> g_Shader1;
Ptr<AGraphicShader> g_Shader2;


int TempInit()
{
	vector<Vtx> vecVtx;
	vector<UINT> vecIdx;

	Vtx v;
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
	g_TriMesh = new AMesh;
	g_TriMesh->Create(vecVtx.data(), vecVtx.size(), vecIdx.data(), vecIdx.size());

	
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
	g_RectMesh = new AMesh;
	g_RectMesh->Create(vecVtx.data(), vecVtx.size(), vecIdx.data(), vecIdx.size());


	// VertexShader 만들기
	// HLSL 로 작성된 VertexShader 함수가 있는 파일의 경로를 찾아낸다. 
	wchar_t szPath[255] = {};
	GetCurrentDirectory(255, szPath);
	wcscat_s(szPath, L"\\std2d.fx");
	
	g_Shader1 = new AGraphicShader;
	g_Shader1->CreateVertexShader(szPath, "VS_Test");
	g_Shader1->CreatePixelShader(szPath, "PS_Test");

	g_Shader2 = new AGraphicShader;
	g_Shader2->CreateVertexShader(szPath, "VS_Test");
	g_Shader2->CreatePixelShader(szPath, "PS_Test2");
	//g_Shader2->SetTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
	
	// 물체생성
	g_Object = new Object;
	g_Object->AddComponent(new CTransform);
	g_Object->AddComponent(new CMeshRender);

	g_Object->GetRender()->SetMesh(g_RectMesh);
	g_Object->GetRender()->SetShader(g_Shader1);


	g_OtherObj = new Object;
	g_OtherObj->AddComponent(new CTransform);
	g_OtherObj->AddComponent(new CMeshRender);
		
	
	g_RectMesh2 = g_RectMesh;
	Vec3 vScale = Vec3(0.3f, 0.3f, 0.3f);
	g_OtherObj->Transform()->SetScale(vScale);
		
	for (int i = 0; i < vecVtx.size(); i++)
	{
		vecVtx[i].vPos *= vScale;
	}
	g_RectMesh2->Create(vecVtx.data(), vecVtx.size(), vecIdx.data(), vecIdx.size());

	g_OtherObj->GetRender()->SetMesh(g_RectMesh2);
	g_OtherObj->GetRender()->SetShader(g_Shader2);

	return S_OK;
}

// 삼각형 물체 그려보기
void TempRender()
{
	// object의 transform 컴포넌트로부터 현재 위치값을 가져옴
	Vec3 vPos = g_Object->Transform()->GetPos();	

	// 키입력이 있으면 물체의 위치정보를 수정한다.
	if (KEY_DOWN(KEY::LEFT))
		vPos.x -= 1.f * DT;
	if (KEY_DOWN(KEY::RIGHT))
		vPos.x += 1.f * DT;
	if (KEY_DOWN(KEY::UP))
		vPos.y += 1.f * DT;
	if (KEY_DOWN(KEY::DOWN))
		vPos.y -= 1.f * DT;

	// 수정된 위치정보를 다시 오브젝트의 transform 컴포넌트에서 세팅
	g_Object->Transform()->SetPos(vPos);		

	// 물체를 그린다.
	g_Object->Render();		

	g_OtherObj->Render();
}
/*

// 정점 정보를 다시 상수버퍼로 보낸다.
	Ptr<ConstBuffer> pCB = Device::GetInst()->GetConstBuffer(CB_TYPE::TRANSFORM);

	for (int i = 0; i < 2; ++i)
	{
		pCB->SetData(&g_ObjPos[i], sizeof(Vec4));
		pCB->Binding();

		// 사용할 쉐이더(파이프라인) 바인딩(설정)
		g_Shader1->Binding();

		// 렌더링 파이프라인 시작
		g_RectMesh->Render();
*/