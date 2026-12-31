#pragma once
#include "Asset.h"

class ATexture :
    public Asset
{
private:
    ScratchImage                        m_Image;  // 저장장치에서 SysMem로 이미지 데이터를 로딩하는 역할
    ComPtr<ID3D11Texture2D>             m_Tex2D;   // SysMem에 로딩된 이미지 데이터를 GPU  공간에 저장 관리하는 역할
    // 용도(BindFlags)에 맞는 View 만 생성되고, 나머지는 nullptr 로 남는다
    ComPtr<ID3D11ShaderResourceView>    m_SRV;     // 셰이더에서 읽는 용도
    ComPtr<ID3D11RenderTargetView>      m_RTV;     // 그림이 그려지는 용도
    ComPtr<ID3D11DepthStencilView>      m_DSV;     // 깊이, 스텐실이 기록되는 용도
    D3D11_TEXTURE2D_DESC                m_Desc;   
    
public:
    virtual int Save(const wstring& _RelativePath) override;
    virtual int Load(const wstring& _RelativePath) override;

public:
    int Create(UINT _Width, UINT _Height, DXGI_FORMAT _Format, UINT _Flag, D3D11_USAGE _Usage);  // 원본이미지 없이 바로 생성
    int Create(ComPtr<ID3D11Texture2D> _Tex2D);  // 이미 만들어진 텍스처(SwapChain 버퍼 등)로 생성
    void ReleaseTexture();  // 텍스처와 View 를 모두 해제 (Entity::Release 와 이름이 겹치면 안 된다)

private:
    int CreateView(ComPtr<ID3D11Texture2D> _Tex2D, DXGI_FORMAT _SRVFormat, DXGI_FORMAT _DSVFormat);

public:
    ComPtr<ID3D11Texture2D> GetTex2D() const { return m_Tex2D; }
    ComPtr<ID3D11ShaderResourceView> GetSRV() const { return m_SRV; }
    ComPtr<ID3D11RenderTargetView> GetRTV() const { return m_RTV; }
    ComPtr<ID3D11DepthStencilView> GetDSV() const { return m_DSV; }
    float GetWidth() const { return m_Desc.Width; }
    float GetHeight() const { return m_Desc.Height; }

public:
    void Binding(UINT _ReigsterNum);
    static void Clear(UINT _ReighterNum);

public:
    ATexture();
    virtual ~ATexture();
};

