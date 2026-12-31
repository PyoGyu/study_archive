#pragma once
#include "Asset.h"

class AGraphicShader : public Asset
{
private:
	ComPtr<ID3DBlob>			m_ErrBlob;

	ComPtr<ID3DBlob>			m_VSBlob; // VS 컴파일 결과
	ComPtr<ID3DBlob>			m_PSBlob; // PS 컴파일 결과

	ComPtr<ID3D11VertexShader>	m_VS;
	ComPtr<ID3D11PixelShader>	m_PS;

	ComPtr<ID3D11InputLayout>	m_Layout;
	D3D11_PRIMITIVE_TOPOLOGY	m_Topology; // 도형 구조정보
	RS_TYPE						m_RSType;	// 레스터라이저 옵션
	BS_TYPE						m_BSType;
	DS_TYPE                     m_DSType;

public:
	virtual int Save(const wstring& _RelativePath) override { return S_OK; }
	virtual int Load(const wstring& _RelativePath) override { return S_OK; }

public:
	GET_SET(D3D11_PRIMITIVE_TOPOLOGY, Topology);
	GET_SET(RS_TYPE, RSType);
	GET_SET(BS_TYPE, BSType);
	GET_SET(DS_TYPE, DSType);

public:
	int CreateVertexShader(const wstring& _Path, const string& _FuncName);
	int CreatePixelShader(const wstring& _Path, const string& _FuncName);

	void Binding();

public:
	AGraphicShader();
	virtual ~AGraphicShader();

};

