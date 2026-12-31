#pragma once
#include "Asset.h"
#include "Layer.h"

class ALevel :
    public Asset
{
private:    
    Ptr<Layer> m_Layer[MAX_LAYER];

public:
    virtual int Save(const wstring& _RelativePath) override;
    virtual int Load(const wstring& _RelativePath) override;

public:
    void Begin();
    void Tick();
    void FinalTick();
    void Render();

public:
    void AddObject(UINT _LayerIdx, Ptr<Object> _Object);
    inline Ptr<Layer> GetLayer(int _Idx) { return m_Layer[_Idx]; }
    void Deregister();

public:
    ALevel();
    virtual ~ALevel();
};

