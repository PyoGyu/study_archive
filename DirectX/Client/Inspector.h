#pragma once
#include "EditorUI.h"
#include "Object.h"

class Inspector :
    public EditorUI
{
private:
    Ptr<Object>     m_Object;
    vector<char>    m_NameBuffer;

public:
    GET(Ptr<Object>, Object);
    void SetObject(Ptr<Object> _Object);
    virtual void Tick_UI() override;

public:
    Inspector();
    virtual ~Inspector();
};
