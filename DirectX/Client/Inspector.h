#pragma once
#include "EditorUI.h"
#include "Object.h"

class Inspector :
    public EditorUI
{
private:
    Ptr<Object>     m_Target;
    vector<char>    m_NameBuffer;

public:
    GET(Ptr<Object>, Target);
    void SetObject(Ptr<Object> _Object);
    virtual void Tick() override;
    virtual void Tick_UI() override;

public:
    Inspector();
    virtual ~Inspector();
};
