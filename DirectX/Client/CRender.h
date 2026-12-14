#pragma once
#include "Component.h"

#include "AMesh.h"
#include "AGraphicShader.h"

class CRender :
    public Component
{
private:
    Ptr<AMesh>               m_Mesh;
    Ptr<AGraphicShader>      m_Shader;

public:    
    GET_SET(Ptr<AMesh>, Mesh)
    GET_SET(Ptr<AGraphicShader>, Shader)

public:
    virtual void Render() = 0;

public:
    CRender(COMPONENT_TYPE _Type);
};

