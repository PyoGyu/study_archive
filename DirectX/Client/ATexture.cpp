#include "pch.h"
#include "ATexture.h"

#include "Device.h"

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

int ATexture::Load(const wstring& _RelativePath)
{
	wstring filePath = CONTENT_PATH;
	filePath += _RelativePath;

	// 문자열을 경로 정보로 보고, 쪼개주는 함수
	wchar_t szExt[20] = {};
	_wsplitpath_s(_RelativePath.c_str(), nullptr, 0, nullptr, 0, nullptr, 0, szExt, 20);

	HRESULT hr = S_OK;

	// DDS 포맷 파일을 로딩
	if (!wcscmp(szExt, L".dds") || !wcscmp(szExt, L".DDS"))
	{
		hr = LoadFromDDSFile(filePath.c_str(), DDS_FLAGS::DDS_FLAGS_NONE, nullptr, m_Image);
	}
	// TGA 포맷 파일 로딩
	else if (!wcscmp(szExt, L".tga") || !wcscmp(szExt, L".TGA"))
	{
		hr = LoadFromTGAFile(filePath.c_str(), nullptr, m_Image);
	}
	// WindowImageComponent(png, jpg, jpeg, bmp)
	else
	{
		hr = LoadFromWICFile(filePath.c_str(), WIC_FLAGS::WIC_FLAGS_NONE, nullptr, m_Image);
	}
	
	if (FAILED(hr))
	{
		return E_FAIL;
	}

	// Desc 채워서 Tex2D 생성 -> view 생성
	CreateShaderResourceView(DEVICE.Get(), m_Image.GetImages()
		, m_Image.GetImageCount()
		, m_Image.GetMetadata()
		, m_SRV.GetAddressOf());

	// view 를 이용해서 원본 tex2d 주소값 알아냄
	m_SRV->GetResource((ID3D11Resource**)m_Tex2D.GetAddressOf());
	assert(m_Tex2D.Get());

	// tex2d 제작옵션 다시 확인
	m_Tex2D->GetDesc(&m_Desc);

	return S_OK;
}


