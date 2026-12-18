#pragma once

#include <d3d11.h>
#pragma comment(lib, "d3d11.lib")

#include <d3dcompiler.h>
#pragma comment(lib, "d3dcompiler.lib")

#include <DirectXMath.h>
#include <DirectXPackedVector.h>

#pragma comment(lib, "dxguid")

#include "SimpleMath.h"
using namespace DirectX;
using namespace DirectX::SimpleMath;

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

// DirectxTex
#include "DirectxTex\\DirectXTex.h"

#ifdef _DEBUG
#pragma comment(lib, "DirectxTex/DirectXTex_debug")
#else
#pragma comment(lib, "DirectxTex/DirectXTex")
#endif

#include "define.h"
#include "enum.h"
#include "struct.h"
#include "Ptr.h"

#include "PathMgr.h"

