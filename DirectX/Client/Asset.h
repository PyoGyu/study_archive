#pragma once
#include "Entity.h"

class Asset :
    public Entity
{
private:
    wstring               m_Key; // 검색할때 사용할 키값
    wstring               m_Path;// 이 에셋이 어떤 파일 경로에서 로딩되는지 출처
    const ASSET_TYPE      m_Type; //에셋의 타입

public:
    GET(wstring, Key);
    GET(wstring, Path);
    GET(ASSET_TYPE, Type);

private:
    void SetKey(const wstring& _Key) { m_Key = _Key; }
    void SetPath(const wstring& _Path) { m_Path = _Path; }

public:
    virtual int Load(const wstring& _RelativePath) { return S_OK; }
    virtual int Save(const wstring& _RelativePath) { return S_OK; }

public:
    Asset(ASSET_TYPE _Type);
    virtual ~Asset();

    friend class AssetMgr;
};

