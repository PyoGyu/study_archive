#include "pch.h"

#include "Device.h"

// 삼각형을 구성할 정점 3개
Vtx g_Vtx[3] = {};

// 정점 정보를 저장할 버퍼(GPU 메모리에 저장
ComPtr<ID3D11Buffer> g_VtxBuffer;

ComPtr<ID3DBlob> g_ErrBlob;

// VertexShader 컴파일 결과물 저장
ComPtr<ID3DBlob> g_VSBlob;
ComPtr<ID3DBlob> g_PSBlob;

// VertexShader Stage 에서 사용할 쉐이더 객체
ComPtr<ID3D11VertexShader> g_VS;

// rasterizerStage 
ComPtr<ID3D11RasterizerState> g_RS;

// PixelShader Stage 에서 사용할 쉐이더 객체
ComPtr<ID3D11PixelShader> g_PS;


// Inputlayout
ComPtr<ID3D11InputLayout> g_Layout;



int TempInit()
{
	// 삼각형을 구성하는 정점의 위치를 설정한다. 
	// NDC(Normalizred Decive Coordinate) 좌표계
	g_Vtx[0].vPos = Vec3(0.f, 1.f, 0.f);
	g_Vtx[0].vColor = Vec4(1.f, 1.f, 1.f, 1.f);

	g_Vtx[1].vPos = Vec3(1.f, -1.f, 0.f);
	g_Vtx[1].vColor = Vec4(1.f, 1.f, 1.f, 1.f);

	g_Vtx[2].vPos = Vec3(-1.f, -1.f, 0.f);
	g_Vtx[2].vColor = Vec4(1.f, 1.f, 1.f, 1.f);

	// 정점 버퍼를 만들어서 정점 정보를 버퍼로 전달
	D3D11_BUFFER_DESC BufferDesc = {};
	
	BufferDesc.ByteWidth = sizeof(Vtx) * 3; // 버퍼 크기	
	BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	BufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	BufferDesc.CPUAccessFlags = D3D10_CPU_ACCESS_WRITE;
	BufferDesc.StructureByteStride = 0;
	
	D3D11_SUBRESOURCE_DATA SubRes = {};
	SubRes.pSysMem = g_Vtx;

	if (FAILED(DEVICE->CreateBuffer(&BufferDesc, &SubRes, g_VtxBuffer.GetAddressOf())))
	{
		return E_FAIL;
	}

	// VertexShader 만들기
	// HLSL 로 작성된 VertexShader 함수가 있는 파일의 경로를 찾아낸다. 
	wchar_t szPath[255] = {};
	GetCurrentDirectory(255, szPath);
	wcscat_s(szPath, L"\\std2d.fx");
	
	// 찾아낸 경로에 있는 파일을 기반으로  VertexShader 함수를 컴파일해서 Blob 에 저정한다. 
	if (FAILED(D3DCompileFromFile(szPath, nullptr
								  , D3D_COMPILE_STANDARD_FILE_INCLUDE
								  , "VS_Test", "vs_5_0"
								  , D3DCOMPILE_DEBUG, 0
								  , g_VSBlob.GetAddressOf()
								  , g_ErrBlob.GetAddressOf()
	)))
	{
		return E_FAIL;
	}

	DEVICE->CreateVertexShader(g_VSBlob->GetBufferPointer(), g_VSBlob->GetBufferSize(), nullptr, g_VS.GetAddressOf());


	// 찾아낸 경로에 있는 파일을 기반으로  VertexShader 함수를 컴파일해서 Blob 에 저정한다. 
	if (FAILED(D3DCompileFromFile(szPath, nullptr
		, D3D_COMPILE_STANDARD_FILE_INCLUDE
		, "VS_Test", "vs_5_0"
		, D3DCOMPILE_DEBUG, 0
		, g_PSBlob.GetAddressOf()
		, g_ErrBlob.GetAddressOf()
	)))
	{
		return E_FAIL;
	}

	// blob 에 저장된 내용으로 vertexshader 객체를 만든다. 
	DEVICE->CreatePixelShader(g_VSBlob->GetBufferPointer(), g_VSBlob->GetBufferSize(), nullptr, g_PS.GetAddressOf());


	// 레이아웃 만들기
	D3D10_INPUT_ELEMENT_DESC ElementDesc[2] = {};

	ElementDesc[0].SemanticName = "POSITION";
	ElementDesc[0].AlignedByteOffset = 0;
	ElementDesc[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
	ElementDesc[0].InputSlot = 0;
	ElementDesc[0].InstanceDataStepRate = 0;
	ElementDesc[0].SemanticIndex = 0;
	ElementDesc[0].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

	ElementDesc[1].SemanticName = "COLOR";
	ElementDesc[1].AlignedByteOffset = 12;
	ElementDesc[1].Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
	ElementDesc[1].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	ElementDesc[1].InputSlot = 0;
	ElementDesc[1].InstanceDataStepRate = 0;
	ElementDesc[1].SemanticIndex = 0;
	

	if(FAILED(DEVICE->CreateInputLayout(ElementDesc, 2
		, g_VSBlob->GetBufferPointer(), g_VSBlob->GetBufferSize()
		, g_Layout.GetAddressOf())))
	{
		return E_FAIL;
	}

	return S_OK;

}

// 삼각형 물체 그려보기
void TempRender()
{
	// 렌더링에 사용할 버텍스 버퍼 설정
	UINT Stride = sizeof(Vtx);
	UINT Offset = 0;
	CONTEXT->IASetVertexBuffers(0, 1, g_VtxBuffer.GetAddressOf(), &Stride, &Offset);

	// 도형의 구조정보 설정 -> 삼각형, 내부면까지 채우기 옵션
	CONTEXT->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// InputLayout(정점 1개의 구조정보)
	CONTEXT->IASetInputLayout(g_Layout.Get());


	// vertexShader  단계에서 사용할 함수를 설정  
	CONTEXT->VSSetShader(g_VS.Get(), nullptr, 0);


	// PixelShader 단계에서 사용할 함수를 설정
	CONTEXT->PSSetShader(g_PS.Get(), nullptr, 0);

	// 렌더링 파이프라인 시작
	CONTEXT->Draw(3, 0);
}