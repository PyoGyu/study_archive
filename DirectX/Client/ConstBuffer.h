#pragma once
#include "Entity.h"

class ConstBuffer :
    public Entity
{
private:
    const CB_TYPE           m_Type; // 상수버퍼의 타입, 용도
    ComPtr<ID3D11Buffer>    m_CB;
    D3D11_BUFFER_DESC       m_Desc;

public:
    int Create(UINT _ByteSize);
    void SetData(void* _Src, UINT _Size = 0);
    void Binding();

public:
    ConstBuffer(CB_TYPE _Type);
    virtual ~ConstBuffer();

};

