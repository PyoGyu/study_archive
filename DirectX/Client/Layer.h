#pragma once
#include "Entity.h"

#include "Object.h"

// Level을 구성하고 있는 오브젝트 그룹
class Layer :
    public Entity
{
private:
    vector<Ptr<Object>>     m_Objects;

public:
    void Begin();
    void Tick();
    void FinalTick();
    void Render();
public:
    void AddObject(Ptr<Object> _Object) { m_Objects.push_back(_Object); }

public:
    Layer();
    virtual ~Layer();

};

