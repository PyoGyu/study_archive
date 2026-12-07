#include "pch.h"
#include "Device.h"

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
	HRESULT result =  D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE
						, nullptr, Flag, 0, 0
						, D3D11_SDK_VERSION, &m_Device, &level, &m_Context
	);

	if (FAILED(result))
	{
		return E_FAIL;
	}

	return S_OK;
}
