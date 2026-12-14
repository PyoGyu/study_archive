#pragma once
#include "Entity.h"

#include "Component.h"
#include "CRender.h"
#include "CTransform.h"

// 게임상에 존재하는 물체의 단위
class Object :
    public Entity
{
    private:
        vector<Ptr<Component>>  m_vecCom;
        Ptr<CTransform>         m_Trans;    // 트랜스폼 컴포넌트는 단 1개만 가질 수 있다.
        Ptr<CRender>            m_Render;   // 렌더링 컴포넌트는 단 1개만 가질 수 있다.

    public:
        void Tick();
        void FinalTick();

        void Render();
        void AddComponent(Ptr<Component> _Com);
        Ptr<Component> GetComponent(COMPONENT_TYPE _Type);
        Ptr<CTransform> Transform() { return m_Trans; }
        Ptr<CRender> GetRender() { return m_Render; }
        
public:
    Object();
    virtual ~Object();
};

