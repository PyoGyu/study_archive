#pragma once
#include "Asset.h"

class AMesh : public Asset
{
private:
	ComPtr<ID3D11Buffer>	m_VB;		// 정점 정보를 저장할 버퍼(GPU 메모리에 저장
	D3D11_BUFFER_DESC		m_VBDesc; 


	ComPtr<ID3D11Buffer>	m_IB;		// 인덱스 버퍼
	D3D11_BUFFER_DESC		m_IBDesc;

	UINT					m_VtxCount;
	UINT					m_IdxCount;

	vector<Vtx>             m_VtxSysMem;
	vector<UINT>            m_IdxSysMem;

public:
	virtual int Save(const wstring& _RelativePath) override;
	virtual int Load(const wstring& _RelativePath) override;

public:
	int Create(Vtx* _VtxSysMem, UINT _VtxCount, UINT* _IdxSysMem, UINT _IdxCount);
	void Binding();
	void Render();

public:
	AMesh();
	virtual ~AMesh();
};

