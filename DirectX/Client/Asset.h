#pragma once
#include "Entity.h"

class Asset :
    public Entity
{
private:
    wstring         m_Key; // 검색할때 사용할 키값
    wstring         m_Path;// 이 에셋이 어떤 파일 경로에서 로딩되는지 출처

public:
    GET(wstring, Key);
    GET(wstring, Path);

private:
    void SetKey(const wstring& _Key) { m_Key = _Key; }
    void SetPath(const wstring& _Path) { m_Path = _Path; }

public:
    Asset();
    virtual ~Asset();
};

