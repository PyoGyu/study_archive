#pragma once
#include "Asset.h"

class ATexture :
    public Asset
{
private:
    ScratchImage                        m_Image;  // 저장장치에서 SysMem로 이미지 데이터를 로딩하는 역할
    ComPtr<ID3D11Texture2D>             m_Tex2D;   // SysMem에 로딩된 이미지 데이터를 GPU  공간에 저장 관리하는 역할
    ComPtr<ID3D11ShaderResourceView>    m_SRV;     // texture id 정보
    D3D11_TEXTURE2D_DESC                m_Desc;   
    
public:
    virtual int Save(const wstring& _RelativePath) override;
    virtual int Load(const wstring& _RelativePath) override;

public:
    int Create(UINT _Width, UINT _Height, DXGI_FORMAT _Format, D3D11_BIND_FLAG _Flag, D3D11_USAGE _Usage);  // 원본이미지 없이 바로 생성
    float GetWidth() const { return m_Desc.Width; }
    float GetHeight() const { return m_Desc.Height; }

public:
    void Binding(UINT _ReigsterNum);
    static void Clear(UINT _ReighterNum);

public:
    ATexture();
    virtual ~ATexture();
};

