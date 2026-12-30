#pragma once
#include "Entity.h"

class StructuredBuffer :
    public Entity
{
private:
    ComPtr<ID3D11Buffer>                m_Buffer;
    ComPtr<ID3D11ShaderResourceView>    m_SRV;
    D3D11_BUFFER_DESC                   m_Desc;

public:
    int Create(UINT _ElementSize, UINT _ElementCount);
    int SetData(const void* _Src, UINT _ElementCount);
    void Binding(UINT _RegisterNum);
    void Clear(UINT _RegisterNum);

public:
    StructuredBuffer();
    virtual ~StructuredBuffer();
};

