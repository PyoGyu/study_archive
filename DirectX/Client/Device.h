#pragma once

#include "ConstBuffer.h"

// GPU 컨트롤 관리자
class Device
{
	SINGLE(Device);

private:
	HWND						m_hMainWnd;
	bool						m_WindowMode;
	Vec2						m_Resolution;

	ComPtr<ID3D11Device>				m_Device;		// Device - GPU에 메모리 할당, 객체 생성
	ComPtr<ID3D11DeviceContext>			m_Context;		// DeviceContext - GPU 동작 실행, 기능 수행

	ComPtr<IDXGISwapChain>				m_SwapChain;	// 렌더타겟 텍스쳐(VRAM)를 화면에 출력(모니터로 출력,(DWN 에게 전달))

	ComPtr<ID3D11Texture2D>				m_RenderTarget; // 화면에 그려질 그림
	ComPtr<ID3D11RenderTargetView>		m_RTV;			// RTTex 의 ID 정보

	ComPtr<ID3D11Texture2D>				m_DepthStencilTarget;	// 그림을 그려나가는 중에 기록되는 깊이정보
	ComPtr<ID3D11DepthStencilView>		m_DSV;			// DSTex 의 ID 정보

	D3D11_VIEWPORT						m_Viewport;		// 렌더타겟을 윈도우 화면 어느 부위에 출력할것인지

	// Rendering Pipeline 의 특정 단계에 영향을 줌
	ComPtr<ID3D11RasterizerState>	m_RS[(UINT)RS_TYPE::END];
	ComPtr<ID3D11BlendState>		m_BS[(UINT)BS_TYPE::END];
	ComPtr<ID3D11DepthStencilState>	m_DS[(UINT)DS_TYPE::END];
	
	// 상수버퍼
	Ptr<ConstBuffer>					m_CB[(UINT)CB_TYPE::END];

	ComPtr<ID3D11SamplerState>			m_Sampler[2];

public:
	int Init(HWND _wnd, UINT _width, UINT _Height, bool _WindowMode);
	int Resize(UINT _Width, UINT _Height); // 창 크기에 맞춰 렌더타겟을 다시 만든다
	void ClearTarget();
	void Present() { m_SwapChain->Present(0, 0); }

	GET(Vec2, Resolution);

	ComPtr<ID3D11Device> GetDevice() { return m_Device; }
	ComPtr<ID3D11DeviceContext> GetContext() { return m_Context; }

private:
	int CreateSwapChain();
	int CreateBuffer();	
	void SetRenderTarget();
	int CreateConstBuffer();
	int CreateRasterizerState();
	int CreateBlendState();
	int CreateDepthStencilState();
	int CreateSampler();

public:
	Ptr<ConstBuffer> GetConstBuffer(CB_TYPE _Type) { return m_CB[(UINT)_Type]; }
	ComPtr<ID3D11RasterizerState> GetRSState(RS_TYPE _Type) { return m_RS[(UINT)_Type]; }
	ComPtr<ID3D11BlendState> GetBSState(BS_TYPE _Type) { return m_BS[(UINT)_Type]; }
	ComPtr<ID3D11DepthStencilState> GetDSState(DS_TYPE _Type) { return m_DS[(UINT)_Type]; }
};

#define DEVICE Device::GetInst()->GetDevice()
#define CONTEXT Device::GetInst()->GetContext()