#pragma once
#include "Entity.h"

#include "Object.h"

// Level을 구성하고 있는 오브젝트 그룹
class Layer :
    public Entity
{
private:
    
    vector<Ptr<Object>>     m_ParentObjects; // 최상위 부모
    vector<Ptr<Object>>     m_Objects; // Layer 소속 모든 물체

    int                     m_LayerIdx;

public:
    void Begin();
    void Tick();
    void FinalTick();
    void Render();
public:
    void AddObject(Ptr<Object> _Object);
    const vector<Ptr<Object>>& GetParentObjects() { return m_ParentObjects; }
    const vector<Ptr<Object>>& GetObjects() { return m_Objects; }

    // 매프레임마다 Layer 소속오브젝트들 등록받음
    void RegisterObject(Ptr<Object> _Object) { m_Objects.push_back(_Object); }

public:
    Layer();
    virtual ~Layer();

private:
    void CollectDead(vector<Ptr<Object>>& _Garbage);
    void CollectDeadObjects(vector<Ptr<Object>>& _Objects, vector<Ptr<Object>>& _Garbage);

    friend class TaskMgr;
    friend class ALevel;
};

