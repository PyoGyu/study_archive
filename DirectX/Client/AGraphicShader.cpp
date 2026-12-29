#include "pch.h"
#include "AGraphicShader.h"

#include "Device.h"

AGraphicShader::AGraphicShader()
	: Asset(ASSET_TYPE::GRAPHICSHADER)
	, m_Topology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
	, m_RSType(RS_TYPE::CULL_BACK)
	, m_BSType(BS_TYPE::DEFAULT)
	, m_DSType(DS_TYPE::LESS)
{
}

AGraphicShader::~AGraphicShader()
{
}


int AGraphicShader::CreateVertexShader(const wstring& _Path, const string& _FuncName)
{
	wstring FilePath = CONTENT_PATH;
	FilePath += _Path;

	// 찾아낸 경로에 있는 파일을 기반으로  VertexShader 함수를 컴파일해서 Blob 에 저정한다. 
	if (FAILED(D3DCompileFromFile(FilePath.c_str(), nullptr
								 , D3D_COMPILE_STANDARD_FILE_INCLUDE
								 , _FuncName.c_str(), "vs_5_0"
								 , D3DCOMPILE_DEBUG, 0
								 , m_VSBlob.GetAddressOf()
								 , m_ErrBlob.GetAddressOf())))
	{
		return E_FAIL;
	}

	// Blob 에 저장된 내용으로 VertexShader 객체를 만든다.
	DEVICE->CreateVertexShader(m_VSBlob->GetBufferPointer()
							  , m_VSBlob->GetBufferSize()
							  , nullptr, m_VS.GetAddressOf());

	// 레이아웃 만들기(layout 정보 생성)
	D3D11_INPUT_ELEMENT_DESC ElementDesc[3] = {};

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

	ElementDesc[2].SemanticName = "TEXCOORD";
	ElementDesc[2].AlignedByteOffset = 28;
	ElementDesc[2].Format = DXGI_FORMAT_R32G32_FLOAT;
	ElementDesc[2].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	ElementDesc[2].InputSlot = 0;
	ElementDesc[2].InstanceDataStepRate = 0;
	ElementDesc[2].SemanticIndex = 0;

	if (FAILED(DEVICE->CreateInputLayout(ElementDesc, 3
		, m_VSBlob->GetBufferPointer(), m_VSBlob->GetBufferSize()
		, m_Layout.GetAddressOf())))
	{
		return E_FAIL;
	}

	return S_OK;
}

int AGraphicShader::CreatePixelShader(const wstring& _Path, const string& _FuncName)
{
	wstring FilePath = CONTENT_PATH;
	FilePath += _Path;

	// 찾아낸 경로에 있는 파일을 기반으로  VertexShader 함수를 컴파일해서 Blob 에 저정한다. 
	if (FAILED(D3DCompileFromFile(FilePath.c_str(), nullptr
								, D3D_COMPILE_STANDARD_FILE_INCLUDE
								, _FuncName.c_str(), "ps_5_0"
								, D3DCOMPILE_DEBUG, 0
								, m_PSBlob.GetAddressOf()
								, m_ErrBlob.GetAddressOf())))
	{
		return E_FAIL;
	}

	// blob 에 저장된 내용으로 vertexshader 객체를 만든다. 
	DEVICE->CreatePixelShader(m_PSBlob->GetBufferPointer()
							, m_PSBlob->GetBufferSize()
							, nullptr, m_PS.GetAddressOf());

	return S_OK;
}

void AGraphicShader::Binding()
{
	// 도형의 구조정보 설정 -> 삼각형, 내부면까지 채우기 옵션
	CONTEXT->IASetPrimitiveTopology(m_Topology);

	// InputLayout(정점 1개의 구조정보)
	CONTEXT->IASetInputLayout(m_Layout.Get());


	// vertexShader  단계에서 사용할 함수를 설정  
	CONTEXT->VSSetShader(m_VS.Get(), nullptr, 0);

	// RasterizerState 설정
	CONTEXT->RSSetState(Device::GetInst()->GetRSState(m_RSType).Get());

	// PixelShader 단계에서 사용할 함수를 설정
	CONTEXT->PSSetShader(m_PS.Get(), nullptr, 0);

	// DepthStencilState
	CONTEXT->OMSetDepthStencilState(Device::GetInst()->GetDSState(m_DSType).Get(), 0);

	// BlendState
	CONTEXT->OMSetBlendState(Device::GetInst()->GetBSState(m_BSType).Get(), nullptr, 0xffffffff);
}
