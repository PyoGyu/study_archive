#include "pch.h"
#include "AssetFile.h"
#include "AMesh.h"

#include "Device.h"

AMesh::AMesh()
	: Asset(ASSET_TYPE::MESH)
	, m_VBDesc{}
	, m_IBDesc{}
	, m_VtxCount(0)
	, m_IdxCount(0)
{}

AMesh::~AMesh()
{}

int AMesh::Create(Vtx* _VtxSysMem, UINT _VtxCount, UINT* _IdxSysMem, UINT _IdxCount)
{
	if (nullptr == _VtxSysMem || nullptr == _IdxSysMem || !_VtxCount || !_IdxCount
		|| _VtxCount > UINT_MAX / sizeof(Vtx) || _IdxCount > UINT_MAX / sizeof(UINT))
		return E_INVALIDARG;

	for (UINT i = 0; i < _IdxCount; ++i)
		if (_IdxSysMem[i] >= _VtxCount)
			return E_INVALIDARG;

	D3D11_BUFFER_DESC VBDesc = {};
	VBDesc.ByteWidth = sizeof(Vtx) * _VtxCount;
	VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	VBDesc.Usage = D3D11_USAGE_DEFAULT;

	D3D11_BUFFER_DESC IBDesc = {};
	IBDesc.ByteWidth = sizeof(UINT) * _IdxCount;
	IBDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	IBDesc.Usage = D3D11_USAGE_DEFAULT;

	ComPtr<ID3D11Buffer> pVB, pIB;
	D3D11_SUBRESOURCE_DATA SubRes = {};
	SubRes.pSysMem = _VtxSysMem;
	if (FAILED(DEVICE->CreateBuffer(&VBDesc, &SubRes, pVB.GetAddressOf())))
		return E_FAIL;

	SubRes.pSysMem = _IdxSysMem;
	if (FAILED(DEVICE->CreateBuffer(&IBDesc, &SubRes, pIB.GetAddressOf())))
		return E_FAIL;

	m_VtxSysMem.assign(_VtxSysMem, _VtxSysMem + _VtxCount);
	m_IdxSysMem.assign(_IdxSysMem, _IdxSysMem + _IdxCount);
	m_VtxCount = _VtxCount;
	m_IdxCount = _IdxCount;
	m_VBDesc = VBDesc;
	m_IBDesc = IBDesc;
	m_VB = pVB;
	m_IB = pIB;
	return S_OK;
}

void AMesh::Binding()
{
	UINT Stride = sizeof(Vtx);
	UINT Offset = 0;

	CONTEXT->IASetVertexBuffers(0, 1, m_VB.GetAddressOf(), &Stride, &Offset);
	CONTEXT->IASetIndexBuffer(m_IB.Get(), DXGI_FORMAT_R32_UINT, 0);
}

void AMesh::Render()
{
	Binding();

	CONTEXT->DrawIndexed(m_IdxCount, 0, 0);
}

int AMesh::Save(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, true);
	wstring name = GetName();
	if (!m_VtxCount || !m_IdxCount || !file.Header(*this, name)
		|| !file.Value(m_VtxCount) || !file.Value(m_IdxCount)
		|| !file.Bytes(m_VtxSysMem.data(), m_VBDesc.ByteWidth)
		|| !file.Bytes(m_IdxSysMem.data(), m_IBDesc.ByteWidth) || !file.FinishAsset(*this, _RelativePath))
		return E_FAIL;

	SetPath(_RelativePath);
	return S_OK;
}

int AMesh::Load(const wstring& _RelativePath)
{
	AssetFile file(_RelativePath, false);
	wstring name;
	UINT vtxCount, idxCount;
	if (!file.Header(*this, name) || !file.Value(vtxCount) || !file.Value(idxCount)
		|| !vtxCount || !idxCount || vtxCount > UINT_MAX / sizeof(Vtx) || idxCount > UINT_MAX / sizeof(UINT)
		|| file.Remaining() != (UINT64)vtxCount * sizeof(Vtx) + (UINT64)idxCount * sizeof(UINT))
		return E_FAIL;

	vector<Vtx> vertices(vtxCount);
	vector<UINT> indices(idxCount);
	if (!file.Bytes(vertices.data(), vtxCount * sizeof(Vtx))
		|| !file.Bytes(indices.data(), idxCount * sizeof(UINT)) || !file.Finish()
		|| FAILED(Create(vertices.data(), vtxCount, indices.data(), idxCount)))
		return E_FAIL;

	file.RestoreGUID(*this);
	SetName(name);
	SetPath(_RelativePath);
	return S_OK;
}

