#pragma once
#include "CRender.h"

// 렌더링 담당 컴포넌트
class CMeshRender :
    public CRender
{
private:

public:
    virtual void FinalTick() override;
    virtual void Render() override;

public:
    CMeshRender();
    virtual ~CMeshRender();
};

