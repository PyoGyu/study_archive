#include "pch.h"
#include "StructuredBuffer.h"

#include "Device.h"

StructuredBuffer::StructuredBuffer()
	: m_Desc{}
{}

StructuredBuffer::~StructuredBuffer()
{}

int StructuredBuffer::Create(UINT _ElementSize, UINT _ElementCount)
{
	if (0 == _ElementSize || 0 == _ElementCount || _ElementCount > UINT_MAX / _ElementSize)
		return E_INVALIDARG;

	D3D11_BUFFER_DESC Desc = {};
	Desc.ByteWidth = _ElementSize * _ElementCount;
	Desc.Usage = D3D11_USAGE_DEFAULT;
	Desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	Desc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
	Desc.StructureByteStride = _ElementSize;

	ComPtr<ID3D11Buffer> pBuffer;
	HRESULT hr = DEVICE->CreateBuffer(&Desc, nullptr, pBuffer.GetAddressOf());
	if (FAILED(hr))
		return hr;

	D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
	SRVDesc.Format = DXGI_FORMAT_UNKNOWN;
	SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
	SRVDesc.Buffer.FirstElement = 0;
	SRVDesc.Buffer.NumElements = _ElementCount;

	ComPtr<ID3D11ShaderResourceView> pSRV;
	hr = DEVICE->CreateShaderResourceView(pBuffer.Get(), &SRVDesc, pSRV.GetAddressOf());
	if (FAILED(hr))
		return hr;

	m_Desc = Desc;
	m_Buffer = pBuffer;
	m_SRV = pSRV;
	return S_OK;
}

int StructuredBuffer::SetData(const void* _Src, UINT _ElementCount)
{
	if (nullptr == m_Buffer.Get())
		return E_FAIL;

	if (0 == _ElementCount)
		return S_OK;

	if (nullptr == _Src || _ElementCount > m_Desc.ByteWidth / m_Desc.StructureByteStride)
		return E_INVALIDARG;

	// Buffer box coordinates are byte offsets.
	D3D11_BOX Box = {};
	Box.right = m_Desc.StructureByteStride * _ElementCount;
	Box.bottom = 1;
	Box.back = 1;

	CONTEXT->UpdateSubresource(m_Buffer.Get(), 0, &Box, _Src, 0, 0);
	return S_OK;
}

static void BindStructuredSRV(UINT _RegisterNum, ID3D11ShaderResourceView* _SRV)
{
	CONTEXT->VSSetShaderResources(_RegisterNum, 1, &_SRV);
	CONTEXT->HSSetShaderResources(_RegisterNum, 1, &_SRV);
	CONTEXT->DSSetShaderResources(_RegisterNum, 1, &_SRV);
	CONTEXT->GSSetShaderResources(_RegisterNum, 1, &_SRV);
	CONTEXT->PSSetShaderResources(_RegisterNum, 1, &_SRV);
}

void StructuredBuffer::Binding(UINT _RegisterNum)
{
	BindStructuredSRV(_RegisterNum, m_SRV.Get());
}

void StructuredBuffer::Clear(UINT _RegisterNum)
{
	BindStructuredSRV(_RegisterNum, nullptr);
}
