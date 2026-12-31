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


// 깊이 텍스처를 셰이더에서도 읽으려면 Typeless 로 만들고, View 마다 포맷을 따로 지정해야 한다
static bool GetDepthFormat(DXGI_FORMAT _Format, DXGI_FORMAT& _Typeless, DXGI_FORMAT& _SRV, DXGI_FORMAT& _DSV)
{
	switch (_Format)
	{
	case DXGI_FORMAT_D16_UNORM:
	case DXGI_FORMAT_R16_TYPELESS:
		_Typeless = DXGI_FORMAT_R16_TYPELESS;
		_SRV = DXGI_FORMAT_R16_UNORM;
		_DSV = DXGI_FORMAT_D16_UNORM;
		return true;
	case DXGI_FORMAT_D24_UNORM_S8_UINT:
	case DXGI_FORMAT_R24G8_TYPELESS:
		_Typeless = DXGI_FORMAT_R24G8_TYPELESS;
		_SRV = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
		_DSV = DXGI_FORMAT_D24_UNORM_S8_UINT;
		return true;
	case DXGI_FORMAT_D32_FLOAT:
	case DXGI_FORMAT_R32_TYPELESS:
		_Typeless = DXGI_FORMAT_R32_TYPELESS;
		_SRV = DXGI_FORMAT_R32_FLOAT;
		_DSV = DXGI_FORMAT_D32_FLOAT;
		return true;
	case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:
	case DXGI_FORMAT_R32G8X24_TYPELESS:
		_Typeless = DXGI_FORMAT_R32G8X24_TYPELESS;
		_SRV = DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS;
		_DSV = DXGI_FORMAT_D32_FLOAT_S8X24_UINT;
		return true;
	default:
		return false;
	}
}

int ATexture::Create(UINT _Width, UINT _Height, DXGI_FORMAT _Format, UINT _Flag, D3D11_USAGE _Usage)
{
	// 렌더타겟과 깊이 타겟은 한 텍스처가 동시에 될 수 없다
	const UINT TargetFlag = D3D11_BIND_RENDER_TARGET | D3D11_BIND_DEPTH_STENCIL;
	if ((_Flag & TargetFlag) == TargetFlag)
		return E_INVALIDARG;

	D3D11_TEXTURE2D_DESC Desc = {};

	// 텍스처 1장
	Desc.ArraySize = 1;

	// 해상도 - 깊이 타겟도 렌더타겟과 해상도가 동일해야 한다. 
	Desc.Width = _Width;
	Desc.Height = _Height;
	Desc.Format = _Format;

	// CPU메모리 접근 옵션 - DYNAMIC 일 때만 CPU 에서 쓸 수 있다
	Desc.Usage = _Usage;
	if (Desc.Usage == D3D11_USAGE_DYNAMIC)
		Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	// 용도
	Desc.BindFlags = _Flag;

	Desc.MipLevels = 1; // 민맵, 저화질 버전 텍스쳐 추가 생성, 1 == 원본
	Desc.SampleDesc.Count = 1;

	DXGI_FORMAT SRVFormat = _Format;
	DXGI_FORMAT DSVFormat = _Format;
	if (_Flag & D3D11_BIND_DEPTH_STENCIL)
	{
		DXGI_FORMAT Typeless = _Format;
		if (!GetDepthFormat(_Format, Typeless, SRVFormat, DSVFormat))
			return E_INVALIDARG;

		if (_Flag & D3D11_BIND_SHADER_RESOURCE)
			Desc.Format = Typeless;
	}

	ComPtr<ID3D11Texture2D> pTex;
	if (FAILED(DEVICE->CreateTexture2D(&Desc, nullptr, pTex.GetAddressOf())))
	{
		return E_FAIL;
	}

	return CreateView(pTex, SRVFormat, DSVFormat);
}

int ATexture::Create(ComPtr<ID3D11Texture2D> _Tex2D)
{
	if (nullptr == _Tex2D.Get())
		return E_INVALIDARG;

	D3D11_TEXTURE2D_DESC Desc = {};
	_Tex2D->GetDesc(&Desc);

	DXGI_FORMAT SRVFormat = Desc.Format;
	DXGI_FORMAT DSVFormat = Desc.Format;
	if (Desc.BindFlags & D3D11_BIND_DEPTH_STENCIL)
	{
		DXGI_FORMAT Typeless = Desc.Format;
		if (!GetDepthFormat(Desc.Format, Typeless, SRVFormat, DSVFormat))
			return E_INVALIDARG;
	}

	return CreateView(_Tex2D, SRVFormat, DSVFormat);
}

int ATexture::CreateView(ComPtr<ID3D11Texture2D> _Tex2D, DXGI_FORMAT _SRVFormat, DXGI_FORMAT _DSVFormat)
{
	D3D11_TEXTURE2D_DESC Desc = {};
	_Tex2D->GetDesc(&Desc);

	ComPtr<ID3D11ShaderResourceView> pSRV;
	ComPtr<ID3D11RenderTargetView> pRTV;
	ComPtr<ID3D11DepthStencilView> pDSV;

	if (Desc.BindFlags & D3D11_BIND_SHADER_RESOURCE)
	{
		CD3D11_SHADER_RESOURCE_VIEW_DESC ViewDesc(_Tex2D.Get(), D3D11_SRV_DIMENSION_TEXTURE2D, _SRVFormat);
		if (FAILED(DEVICE->CreateShaderResourceView(_Tex2D.Get(), &ViewDesc, pSRV.GetAddressOf())))
			return E_FAIL;
	}

	if (Desc.BindFlags & D3D11_BIND_RENDER_TARGET)
	{
		if (FAILED(DEVICE->CreateRenderTargetView(_Tex2D.Get(), nullptr, pRTV.GetAddressOf())))
			return E_FAIL;
	}

	if (Desc.BindFlags & D3D11_BIND_DEPTH_STENCIL)
	{
		CD3D11_DEPTH_STENCIL_VIEW_DESC ViewDesc(_Tex2D.Get(), D3D11_DSV_DIMENSION_TEXTURE2D, _DSVFormat);
		if (FAILED(DEVICE->CreateDepthStencilView(_Tex2D.Get(), &ViewDesc, pDSV.GetAddressOf())))
			return E_FAIL;
	}

	// 모두 성공했을 때만 기존 텍스처를 교체한다
	m_Image.Release();
	m_Desc = Desc;
	m_Tex2D = _Tex2D;
	m_SRV = pSRV;
	m_RTV = pRTV;
	m_DSV = pDSV;

	return S_OK;
}

void ATexture::ReleaseTexture()
{
	m_Image.Release();
	m_SRV.Reset();
	m_RTV.Reset();
	m_DSV.Reset();
	m_Tex2D.Reset();
	m_Desc = {};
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
	m_RTV.Reset();
	m_DSV.Reset();
	m_Tex2D = pTex;
	m_Tex2D->GetDesc(&m_Desc);
	SetPath(_RelativePath);
	return S_OK;
}

