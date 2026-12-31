#pragma once
#include "Asset.h"

#include "AGraphicShader.h"
#include "ATexture.h"

class AMaterial :
    public Asset
{
private:
    Ptr<AGraphicShader> m_Shader;

    tMtrlConst          m_Const;
    Ptr<ATexture>       m_Tex[(UINT)TEX_PARAM::TEX_END];

    RENDER_DOMAIN       m_Domain;

public:
    virtual int Save(const wstring& _RelativePath) override;
    virtual int Load(const wstring& _RelativePath) override;

public:
    GET_SET(Ptr<AGraphicShader>, Shader);
    GET_SET(RENDER_DOMAIN, Domain);

    void SetTexture(TEX_PARAM _Param, Ptr<ATexture> _Tex) { m_Tex[(UINT)_Param] = _Tex; }
    Ptr<ATexture> GeTexture(TEX_PARAM _Param) { return m_Tex[(UINT)_Param]; }

    void SetScalarParam(SCALAR_PARAM _Param, void* _Data);

public:
    void Binding();

    AMaterial();
    virtual ~AMaterial();
};

