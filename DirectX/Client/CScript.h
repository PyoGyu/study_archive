#pragma once
#include "Component.h"

#include "KeyMgr.h"
#include "TimeMgr.h"

class CCollider2D;

class CScript :
    public Component
{
private:

public:
    virtual void Tick() = 0;
    virtual void FinalTick() {};

    virtual void BeginOverlap(CCollider2D* _Other) {}
    virtual void Overlap(CCollider2D* _Other) {}
    virtual void EndOverlap(CCollider2D* _Other) {}

public:
    class CTransform* Transform();

public:
    CScript();
    virtual ~CScript();
};

