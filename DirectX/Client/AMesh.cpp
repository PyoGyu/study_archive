#include "pch.h"
#include "AMesh.h"

#include "Device.h"

AMesh::AMesh()
	: Asset(ASSET_TYPE::MESH)
{
}

AMesh::~AMesh()
{
}

int AMesh::Create(Vtx* _VtxSysMem, UINT _VtxCount, UINT* _IdxSysMem, UINT _IdxCount)
{
	m_VtxCount = _VtxCount;
	m_IdxCount = _IdxCount;

	m_VBDesc.ByteWidth = sizeof(Vtx) * _VtxCount; // 버퍼 크기	
	m_VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	m_VBDesc.Usage = D3D11_USAGE_DEFAULT;
	m_VBDesc.CPUAccessFlags = 0;
	m_VBDesc.StructureByteStride = 0;

	D3D11_SUBRESOURCE_DATA SubRes = {};
	SubRes.pSysMem = _VtxSysMem;

	if (FAILED(DEVICE->CreateBuffer(&m_VBDesc, &SubRes, m_VB.GetAddressOf())))
	{
		return E_FAIL;
	}

	// 인덱스 정보가 저장되는 버퍼 생성
	m_IBDesc.ByteWidth = sizeof(UINT) * _IdxCount; // 버퍼 크기	
	m_IBDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	m_IBDesc.Usage = D3D11_USAGE_DEFAULT;
	m_IBDesc.CPUAccessFlags = 0;
	m_IBDesc.StructureByteStride = 0;

	SubRes.pSysMem = _IdxSysMem;

	if (FAILED(DEVICE->CreateBuffer(&m_IBDesc, &SubRes, m_IB.GetAddressOf())))
	{
		return E_FAIL;
	}

	return S_OK;
}

void AMesh::Binding()
{
	// 렌더링에 사용할 버텍스 버퍼와 인덱스 버퍼 전달 
	UINT Stride = sizeof(Vtx);
	UINT Offset = 0;
	CONTEXT->IASetVertexBuffers(0, 1, m_VB.GetAddressOf(), &Stride, &Offset);
	CONTEXT->IASetIndexBuffer(m_IB.Get(), DXGI_FORMAT_R32_UINT, 0);
}

void AMesh::Render()
{
	Binding();

	// 렌더링 파이프라인 시작
	//CONTEXT->Draw(6, 0);
	CONTEXT->DrawIndexed(m_IdxCount, 0, 0);
}


