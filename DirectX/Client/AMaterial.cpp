#include "pch.h"
#include "AMaterial.h"

#include "Device.h"


AMaterial::AMaterial()
	: Asset(ASSET_TYPE::MATERIAL)
{
}

AMaterial::~AMaterial()
{
}

void AMaterial::Binding()
{
	// Texture 들을 배열 인덱스에 맞는 번호로 t 레지스터에 바인딩
	for (UINT i = 0; i < (UINT)TEX_PARAM::TEX_END; ++i)
	{
		if (nullptr != m_Tex[i])
		{
			m_Tex[i]->Binding(i);
			m_Const.bTex[i] = 1;
		}
		else
		{
			ATexture::Clear(i);
			m_Const.bTex[i] = 0;
		}

	}

	// 재질에 세팅해둔 상수데이터를 상수버퍼를 통해서 b1 레지스터로 바인딩
	static Ptr<ConstBuffer> pCB = Device::GetInst()->GetConstBuffer(CB_TYPE::MATERIAL);
	pCB->SetData(&m_Const);
	pCB->Binding();

	if (nullptr != m_Shader)
		m_Shader->Binding();
}

void AMaterial::SetScalarParam(SCALAR_PARAM _Param, void* _Data)
{
	switch (_Param)
	{
	case SCALAR_PARAM::INT_0:
	case SCALAR_PARAM::INT_1:
	case SCALAR_PARAM::INT_2:
	case SCALAR_PARAM::INT_3:
	{
		m_Const.iArr[(UINT)_Param] = *((int*)_Data);
	}
		break;
	case SCALAR_PARAM::FLOAT_0:
	case SCALAR_PARAM::FLOAT_1:
	case SCALAR_PARAM::FLOAT_2:
	case SCALAR_PARAM::FLOAT_3:
	{
		m_Const.fArr[(UINT)_Param - (UINT)SCALAR_PARAM::FLOAT_0] = *((float*)_Data);
	}
		break;
	case SCALAR_PARAM::VEC2_0:
	case SCALAR_PARAM::VEC2_1:
	case SCALAR_PARAM::VEC2_2:
	case SCALAR_PARAM::VEC2_3:
	{
		m_Const.v2Arr[(UINT)_Param - (UINT)SCALAR_PARAM::VEC2_0] = *((Vec2*)_Data);
	}
		break;
	case SCALAR_PARAM::VEC4_0:
	case SCALAR_PARAM::VEC4_1:
	case SCALAR_PARAM::VEC4_2:
	case SCALAR_PARAM::VEC4_3:
	{
		m_Const.v4Arr[(UINT)_Param - (UINT)SCALAR_PARAM::VEC4_0] = *((Vec4*)_Data);
	}
		break;
	case SCALAR_PARAM::MAT_0:
	case SCALAR_PARAM::MAT_1:
	{
		m_Const.matArr[(UINT)_Param - (UINT)SCALAR_PARAM::MAT_0] = *((Matrix*)_Data);
	}
		break;
	}
}
