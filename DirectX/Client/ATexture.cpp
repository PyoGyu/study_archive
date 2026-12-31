#include "pch.h"
#include "AssetFile.h"
#include "ATexture.h"

#include "Device.h"
#include <cwctype>

ATexture::ATexture()
	: Asset(ASSET_TYPE::TEXTURE)
	, m_Desc{}
{
}

ATexture::~ATexture()
{
}

void ATexture::Binding(UINT _ReigsterNum)
{
	CONTEXT->PSSetShaderResources(_ReigsterNum, 1, m_SRV.GetAddressOf());
}

void ATexture::Clear(UINT _ReighterNum)
{
	ID3D11ShaderResourceView* pSRV = nullptr;
	CONTEXT->PSSetShaderResources(_ReighterNum, 1, &pSRV);
}


int ATexture::Create(UINT _Width, UINT _Height, DXGI_FORMAT _Format, D3D11_BIND_FLAG _Flag, D3D11_USAGE _Usage)
{
	// 텍스처 1장
	m_Desc.ArraySize = 1;

	// 해상도 - 깊이 타겟도 렌더타겟과 해상도가 동일해야 한다. 
	m_Desc.Width = _Width;
	m_Desc.Height = _Height;
	m_Desc.Format = _Format;

	// CPU메모리 접근 옵션 - CPU 접근 불가 
	m_Desc.Usage = _Usage;
	if (m_Desc.Usage == D3D11_USAGE_DYNAMIC)
		m_Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	else
		m_Desc.CPUAccessFlags = 0;
	

	// 용도
	m_Desc.BindFlags = _Flag;

	m_Desc.MipLevels = 1; // 민맵, 저화질 버전 텍스쳐 추가 생성, 1 == 원본
	m_Desc.MiscFlags = 0;
	m_Desc.SampleDesc.Count = 1;
	m_Desc.SampleDesc.Quality = 0;

	if (FAILED(DEVICE->CreateTexture2D(&m_Desc, nullptr, m_Tex2D.GetAddressOf())))
	{
		return E_FAIL;
	}
	if (FAILED(DEVICE->CreateShaderResourceView(m_Tex2D.Get(), nullptr, m_SRV.GetAddressOf())))
	{
		return E_FAIL;
	}

	return S_OK;
}

static wstring TextureExtension(const wstring& _Path)
{
	size_t pos = _Path.find_last_of(L'.');
	wstring ext = pos == wstring::npos ? L"" : _Path.substr(pos);
	for (auto& ch : ext)
		ch = (wchar_t)towlower(ch);
	return ext;
}

int ATexture::Save(const wstring& _RelativePath)
{
	if (!m_Tex2D.Get())
		return E_FAIL;

	ScratchImage image;
	if (FAILED(CaptureTexture(DEVICE.Get(), CONTEXT.Get(), m_Tex2D.Get(), image)))
		return E_FAIL;

	wstring ext = TextureExtension(_RelativePath);
	Blob blob;
	HRESULT hr = E_FAIL;
	if (ext == L".dds")
		hr = SaveToDDSMemory(image.GetImages(), image.GetImageCount(), image.GetMetadata(), DDS_FLAGS_NONE, blob);
	else if (ext == L".tga")
		hr = SaveToTGAMemory(*image.GetImage(0, 0, 0), blob);
	else
	{
		WICCodecs codec;
		if (ext == L".png")
			codec = WIC_CODEC_PNG;
		else if (ext == L".bmp")
			codec = WIC_CODEC_BMP;
		else if (ext == L".jpg" || ext == L".jpeg")
			codec = WIC_CODEC_JPEG;
		else if (ext == L".tif" || ext == L".tiff")
			codec = WIC_CODEC_TIFF;
		else
			return E_INVALIDARG;
		hr = SaveToWICMemory(*image.GetImage(0, 0, 0), WIC_FLAGS_NONE, GetWICCodec(codec), blob);
	}

	if (FAILED(hr))
		return hr;

	AssetFile file(_RelativePath, true);
	if (!file.Bytes(blob.GetBufferPointer(), blob.GetBufferSize()) || !file.FinishAsset(*this, _RelativePath))
		return E_FAIL;
	SetPath(_RelativePath);
	return S_OK;
}

int ATexture::Load(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, false);
	if (!file.Remaining() || file.Remaining() > UINT_MAX)
		return E_FAIL;

	vector<BYTE> bytes((size_t)file.Remaining());
	if (!file.Bytes(bytes.data(), bytes.size()) || !file.Finish())
		return E_FAIL;

	ScratchImage image;
	wstring ext = TextureExtension(_RelativePath);
	HRESULT hr;
	if (ext == L".dds")
		hr = LoadFromDDSMemory(bytes.data(), bytes.size(), DDS_FLAGS_NONE, nullptr, image);
	else if (ext == L".tga")
		hr = LoadFromTGAMemory(bytes.data(), bytes.size(), nullptr, image);
	else
		hr = LoadFromWICMemory(bytes.data(), bytes.size(), WIC_FLAGS_NONE, nullptr, image);

	if (FAILED(hr))
		return hr;

	ComPtr<ID3D11ShaderResourceView> pSRV;
	hr = CreateShaderResourceView(DEVICE.Get(), image.GetImages(), image.GetImageCount(),
		image.GetMetadata(), pSRV.GetAddressOf());
	if (FAILED(hr))
		return hr;

	ComPtr<ID3D11Resource> pResource;
	ComPtr<ID3D11Texture2D> pTex;
	pSRV->GetResource(pResource.GetAddressOf());
	if (FAILED(pResource.As(&pTex)))
		return E_FAIL;

	m_Image = std::move(image);
	m_SRV = pSRV;
	m_Tex2D = pTex;
	m_Tex2D->GetDesc(&m_Desc);
	SetPath(_RelativePath);
	return S_OK;
}

