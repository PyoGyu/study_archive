#include "pch.h"
#include "Device.h"

#include "ConstBuffer.h"

Device::Device()
{
}

Device::~Device()
{
}

int Device::Init(HWND _wnd, UINT _width, UINT _Height, bool _WindowMode)
{
	// 윈도우 핸들
	m_hMainWnd = _wnd;

	// 창모드 실행정보
	m_WindowMode = _WindowMode;

	// 렌더타겟 해상도
	m_Resolution = Vec2(_width, _Height);

	UINT Flag = D3D11_CREATE_DEVICE_DEBUG;
	D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL::D3D_FEATURE_LEVEL_11_0;

	// Device, Context
	HRESULT result = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE
		, nullptr, Flag, 0, 0
		, D3D11_SDK_VERSION, m_Device.GetAddressOf(), &level, m_Context.GetAddressOf()
	);

	if (FAILED(result))
	{
		return E_FAIL;
	}

	// SwapChain
	// GPU 메모리(VRAM) 공간에 Texture(RendgerTarget 용도) 게임 장면이 그려지면,
	// 이 이미지를 윈도우 영역에 출력되도록 전달
	if (FAILED(CreateSwapChain()))
	{
		return E_FAIL;
	}
	
	if (FAILED(CreateBuffer()))
	{
		return E_FAIL;
	} 	

	SetRenderTarget();

	// 자주 사용할 레스터라이저 스테이트 4종류 생성
	if (FAILED(CreateRasterizerState()))
	{
		return E_FAIL;
	}

	if (FAILED(CreateBlendState()))
	{
		return E_FAIL;
	}

	// 자주 사용하는 DepthStencilState 6종류 만들기
	if (FAILED(CreateDepthStencilState()))
	{
		return E_FAIL;
	}

	// 자주 사용할 샘플러 제작해두기
	if (FAILED(CreateSampler()))
	{
		return E_FAIL;
	}

	// 상수버퍼 생성
	if (FAILED(CreateConstBuffer()))
	{
		return E_FAIL;
	}

	return S_OK;
}

void Device::SetRenderTarget()
{
	// 렌더타겟, 깊이 타겟 출력 설정
	// 렌더링 파이프라인 과정에서 마지막에 그림을 출력시킬 목적지 설정
	m_Context->OMSetRenderTargets(1, m_RTV.GetAddressOf(), m_DSV.Get());

	//Vec4 vColor = Vec4(1.f, 0.752941f, 0.796078f, 0.f);
	//m_Context->ClearRenderTargetView(m_RTV.Get(), vColor);
	//m_Context->ClearDepthStencilView(m_DSV.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);

	// viewport 설정
	m_Viewport.TopLeftX = 0;
	m_Viewport.TopLeftY = 0;
	m_Viewport.Width = m_Resolution.x;
	m_Viewport.Height = m_Resolution.y;
	m_Viewport.MinDepth = 0.f;
	m_Viewport.MaxDepth = 1.f;
	CONTEXT->RSSetViewports(1, &m_Viewport);
}

int Device::Resize(UINT _Width, UINT _Height)
{
	// 초기화 전이거나, 최소화되어 크기가 없으면 무시
	if (nullptr == m_SwapChain.Get() || 0 == _Width || 0 == _Height)
		return S_OK;

	if (_Width == (UINT)m_Resolution.x && _Height == (UINT)m_Resolution.y)
		return S_OK;

	// 백버퍼를 참조하는 곳이 남아있으면 ResizeBuffers 가 실패하므로 먼저 모두 해제한다
	m_Context->OMSetRenderTargets(0, nullptr, nullptr);
	m_RTV.Reset();
	m_DSV.Reset();
	m_RenderTarget.Reset();
	m_DepthStencilTarget.Reset();

	if (FAILED(m_SwapChain->ResizeBuffers(0, _Width, _Height, DXGI_FORMAT_UNKNOWN, 0)))
	{
		return E_FAIL;
	}

	m_Resolution = Vec2((float)_Width, (float)_Height);

	if (FAILED(CreateBuffer()))
	{
		return E_FAIL;
	}

	SetRenderTarget();

	return S_OK;
}

void Device::ClearTarget()
{
	Vec4 vColor = Vec4(0.3f, 0.3f, 0.3f, 0.f);
	m_Context->ClearRenderTargetView(m_RTV.Get(), vColor);
	m_Context->ClearDepthStencilView(m_DSV.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);
}


int Device::CreateSwapChain()
{
	DXGI_SWAP_CHAIN_DESC Desc = {};

	// dx12의 경우 드라이버 최적화 없이 프로그래머가 로우레벨 함수를 직접 제어함.
	Desc.BufferCount = 1; // dx12 버전의 경우 직접 더블버퍼링 기술을 구혀하기 위해서 버퍼개수를 2개로 지정

	// 윈도우 화면영역 크기 == 렌더타겟 해상도
	Desc.BufferDesc.Width = (UINT)m_Resolution.x;
	Desc.BufferDesc.Height = (UINT)m_Resolution.y;
	
	// 픽셀 하나의 타입
	Desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;

	Desc.BufferDesc.RefreshRate.Denominator = 1;
	Desc.BufferDesc.RefreshRate.Numerator = 60;

	Desc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
	Desc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;

	// 버퍼(텍스처)의 사용용도가 렌더타겟이다.
	Desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

	// 창모드
	Desc.Windowed = m_WindowMode;

	// 스왑체인 출력 목적지 윈도우가 어딘지 알아야 함
	Desc.OutputWindow = m_hMainWnd;

	// 이전 프레임 장면 유지할 필요 없다. 
	Desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	Desc.SampleDesc.Count = 1;
	Desc.SampleDesc.Quality = 0;
	Desc.Flags = 0;

	// SwapChain 생성요청
	ComPtr<IDXGIDevice> pDevice = nullptr;
	ComPtr <IDXGIAdapter> pAdapter = nullptr;
	ComPtr <IDXGIFactory> pFactory = nullptr;

	m_Device->QueryInterface(__uuidof(IDXGIDevice), (void**)pDevice.GetAddressOf());
	pDevice->GetParent(__uuidof(IDXGIAdapter), (void**)pAdapter.GetAddressOf());
	pAdapter->GetParent(__uuidof(IDXGIFactory), (void**)pFactory.GetAddressOf());

	if (FAILED(pFactory->CreateSwapChain(m_Device.Get(), &Desc, m_SwapChain.GetAddressOf())))
	{
		return E_FAIL;
	}

	return 0;
}

int Device::CreateBuffer()
{
	// 렌더 타겟의 스왚체인과 함께 이미 만들어져있는 상태이다. 
	// 따라서 SwapChain 으로부터 가져와야한다.
	// GetBuffer 함수를 사용하면 SwapChain 이 들고있는 RenderTarget 텍스쳐의 Refcount가 1증가한다. 
	m_SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)m_RenderTarget.GetAddressOf());

	// DepthStencilTarget 은 직접 제작해야 함
	// m_DepthStencilTarget 제작하기
	D3D11_TEXTURE2D_DESC Desc = {};

	// 텍스처 1장
	Desc.ArraySize			= 1;

	// 해상도 - 깊이 타겟도 렌더타겟과 해상도가 동일해야 한다. 
	Desc.Width				= (UINT)m_Resolution.x;
	Desc.Height				= (UINT)m_Resolution.y;
	Desc.Format				= DXGI_FORMAT_D24_UNORM_S8_UINT;

	// CPU메모리 접근 옵션 - CPU 접근 불가 
	Desc.CPUAccessFlags		= 0;
	Desc.Usage				= D3D11_USAGE_DEFAULT;

	// 용도
	Desc.BindFlags			= D3D11_BIND_DEPTH_STENCIL;

	Desc.MipLevels			= 1; // 민맵, 저화질 버전 텍스쳐 추가 생성, 1 == 원본
	Desc.MiscFlags			= 0;
	Desc.SampleDesc.Count	= 1;
	Desc.SampleDesc.Quality = 0;

	if (FAILED(m_Device->CreateTexture2D(&Desc, nullptr, m_DepthStencilTarget.GetAddressOf())))
	{
		return E_FAIL;
	}

	// RenderTargetView
	if (FAILED(m_Device->CreateRenderTargetView(m_RenderTarget.Get(), nullptr, m_RTV.GetAddressOf())))
	{
		return E_FAIL;
	}

	// DepthStencilView
	if (FAILED(m_Device->CreateDepthStencilView(m_DepthStencilTarget.Get(), nullptr, m_DSV.GetAddressOf())))
	{
		return E_FAIL;
	}	

	return S_OK;
}

int Device::CreateRasterizerState()
{
	D3D11_RASTERIZER_DESC Desc = {};

	// CULL_BACk : 기본
	m_RS[(UINT)RS_TYPE::CULL_BACK] = nullptr;

	// CULL_FRONT
	Desc.CullMode = D3D11_CULL_FRONT;
	Desc.FillMode = D3D11_FILL_SOLID;

	DEVICE->CreateRasterizerState(&Desc, m_RS[(UINT)RS_TYPE::CULL_FRONT].GetAddressOf());
	
	// Wire Frame
	Desc.CullMode = D3D11_CULL_NONE;
	Desc.FillMode = D3D11_FILL_WIREFRAME;

	DEVICE->CreateRasterizerState(&Desc, m_RS[(UINT)RS_TYPE::WIRE_FRAME].GetAddressOf());

	// CULL None
	Desc.CullMode = D3D11_CULL_NONE;
	Desc.FillMode = D3D11_FILL_SOLID;

	DEVICE->CreateRasterizerState(&Desc, m_RS[(UINT)RS_TYPE::CULL_NONE].GetAddressOf());

	return S_OK;
}

int Device::CreateBlendState()
{
	D3D11_BLEND_DESC Desc = {};

	// Default
	m_BS[(UINT)BS_TYPE::DEFAULT] = nullptr;

	// AlphaBlend
	Desc.AlphaToCoverageEnable = false;
	Desc.IndependentBlendEnable = false;

	// TargetRGB = (SrcRGB x SrcA) + (DestRGB x (1-SrcA))
	Desc.RenderTarget[0].BlendEnable = true;
	Desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	Desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD; // +
	Desc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;	   // SrcRGB x SrcA	
	Desc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;// DstRGB x (1 - SrcA)

	Desc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	Desc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	Desc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;

	if (FAILED(DEVICE->CreateBlendState(&Desc, m_BS[(UINT)BS_TYPE::ALPHABLEND].GetAddressOf())))
	{
		return E_FAIL;
	}
	

	// One One
	Desc.AlphaToCoverageEnable = false;
	Desc.IndependentBlendEnable = false;

	// TargetRGB = (SrcRGB x 1) + (DestRGB x 1)
	Desc.RenderTarget[0].BlendEnable = true;
	Desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	Desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD; // +
	Desc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE; // SrcRGB x 1	
	Desc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;// DstRGB x 1

	Desc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	Desc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	Desc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;

	if (FAILED(DEVICE->CreateBlendState(&Desc, m_BS[(UINT)BS_TYPE::ONE_ONE].GetAddressOf())))
	{
		return E_FAIL;
	}

	return S_OK;
}

int Device::CreateDepthStencilState()
{
	// Direct3D default: LESS, depth writes enabled, stencil disabled.
	m_DS[(UINT)DS_TYPE::LESS] = nullptr;

	CD3D11_DEPTH_STENCIL_DESC Desc(D3D11_DEFAULT);

	Desc.DepthFunc = D3D11_COMPARISON_GREATER;
	if (FAILED(DEVICE->CreateDepthStencilState(&Desc, m_DS[(UINT)DS_TYPE::GREATER].GetAddressOf())))
		return E_FAIL;

	Desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	if (FAILED(DEVICE->CreateDepthStencilState(&Desc, m_DS[(UINT)DS_TYPE::LESS_EQUAL].GetAddressOf())))
		return E_FAIL;

	// Keep depth enabled so that an unconditional pass still writes depth.
	Desc.DepthFunc = D3D11_COMPARISON_ALWAYS;
	if (FAILED(DEVICE->CreateDepthStencilState(&Desc, m_DS[(UINT)DS_TYPE::NO_TEST].GetAddressOf())))
		return E_FAIL;

	Desc.DepthFunc = D3D11_COMPARISON_LESS;
	Desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	if (FAILED(DEVICE->CreateDepthStencilState(&Desc, m_DS[(UINT)DS_TYPE::NO_WRITE].GetAddressOf())))
		return E_FAIL;

	Desc.DepthEnable = FALSE;
	Desc.DepthFunc = D3D11_COMPARISON_ALWAYS;
	if (FAILED(DEVICE->CreateDepthStencilState(&Desc, m_DS[(UINT)DS_TYPE::NO_TEST_NO_WRITE].GetAddressOf())))
		return E_FAIL;

	return S_OK;
}


int Device::CreateSampler()
{
	D3D11_SAMPLER_DESC Desc = {};

	Desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	Desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	Desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	Desc.Filter = D3D11_FILTER_ANISOTROPIC; // 이방성 필터링(3D 환경에서 왜곡을 보정해주는 방식)

	if (FAILED(DEVICE->CreateSamplerState(&Desc, m_Sampler[0].GetAddressOf())))
	{
		return E_FAIL;
	}

	Desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	Desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	Desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	Desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT; // 2D 필터링

	if (FAILED(DEVICE->CreateSamplerState(&Desc, m_Sampler[1].GetAddressOf())))
	{
		return E_FAIL;
	}

	CONTEXT->PSSetSamplers(0, 1, m_Sampler[0].GetAddressOf()); // s0
	CONTEXT->PSSetSamplers(1, 1, m_Sampler[1].GetAddressOf()); // s1

	return 0;
}


int Device::CreateConstBuffer()
{
	m_CB[(UINT)CB_TYPE::TRANSFORM] = new ConstBuffer(CB_TYPE::TRANSFORM);
	m_CB[(UINT)CB_TYPE::TRANSFORM]->Create(sizeof(tTransform));

	m_CB[(UINT)CB_TYPE::MATERIAL] = new ConstBuffer(CB_TYPE::MATERIAL);	
	m_CB[(UINT)CB_TYPE::MATERIAL]->Create(sizeof(tMtrlConst));

	return 0;
}

