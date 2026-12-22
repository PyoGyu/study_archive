#include "pch.h"
#include "ConstBuffer.h"

#include "Device.h"

ConstBuffer::ConstBuffer(CB_TYPE _Type)
	:m_Type(_Type)
{
}

ConstBuffer::~ConstBuffer()
{
}

int ConstBuffer::Create(UINT _ByteSize)
{
	// 상수버퍼 크기는 반드시 16의 배수여야 한다.
	assert(!(_ByteSize % 16));

	// 정점 버퍼를 만들어서 정점 정보를 버퍼로 전달
	m_Desc = {};
	// 물체의 위치정보만 간단하게 전달시킬 용도의 버퍼(상수버퍼)
	m_Desc.ByteWidth = _ByteSize; // 16 바이트 정렬 필요, 16의 배수여야 함	
	m_Desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	m_Desc.Usage = D3D11_USAGE_DYNAMIC;
	m_Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	m_Desc.StructureByteStride = 0;

	if (FAILED(DEVICE->CreateBuffer(&m_Desc, nullptr, m_CB.GetAddressOf())))
	{
		return E_FAIL;
	}

	return S_OK;
}

void ConstBuffer::SetData(void* _Src, UINT _Size)
{
	if (_Size == 0)
	{
		_Size = m_Desc.ByteWidth;
	}

	// 정점 정보를 다시 버텍스 버퍼로 보낸다. 
	D3D11_MAPPED_SUBRESOURCE mapSub = {};
	CONTEXT->Map(m_CB.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSub);

	memcpy_s(mapSub.pData, m_Desc.ByteWidth, _Src, _Size);

	CONTEXT->Unmap(m_CB.Get(), 0);
}

void ConstBuffer::Binding()
{
	// 위치정보가 들어있는 상수 버퍼를 0번 슬롯에 전달
	CONTEXT->VSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
	CONTEXT->HSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
	CONTEXT->DSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
	CONTEXT->GSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());	
	CONTEXT->PSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
}