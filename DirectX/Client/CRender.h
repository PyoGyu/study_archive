#pragma once
#include "Component.h"

#include "AMesh.h"
#include "AMaterial.h"

class CRender :
    public Component
{
private:
    Ptr<AMesh>               m_Mesh;
    Ptr<AMaterial>           m_Mtrl;

public:    
    GET_SET(Ptr<AMesh>, Mesh)
    GET_SET(Ptr<AMaterial>, Mtrl)

public:
    virtual void Render() = 0;

protected:
    void RenderSprite(Ptr<class ASprite> _Sprite);

public:
    CRender(COMPONENT_TYPE _Type);
};

