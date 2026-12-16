#pragma once
#include "Entity.h"

#include "components.h"
#include "CScript.h"

// 게임상에 존재하는 물체의 단위
class Object :
    public Entity
{
    private:
        vector<Ptr<Component>>  m_vecCom;      // script 를 제외한 컴포넌트들
        vector<Ptr<CScript>>    m_vecScripts;; // script 류 컴포넌트만 따로 관리

        Ptr<CTransform>         m_Trans;    // 트랜스폼 컴포넌트는 단 1개만 가질 수 있다.
        Ptr<CRender>            m_Render;   // 렌더링 컴포넌트는 단 1개만 가질 수 있다.

    public:
        void Begin();
        void Tick();
        void FinalTick();

        void Render();
        void AddComponent(Ptr<Component> _Com);
        Ptr<Component> GetComponent(COMPONENT_TYPE _Type);
        Ptr<CTransform> Transform() { return m_Trans; }
        Ptr<CRender> GetRender() { return m_Render; }
    
        template<typename T>
        Ptr<T> GetComponent();

public:
    Object();
    virtual ~Object();
};

template<typename T>
inline Ptr<T> Object::GetComponent()
{
    T* pCom = nullptr;

    for (size_t i = 0; i < m_vecCom.size(); ++i)
    {
        if (pCom = dynamic_cast<T*>(m_vecCom[i].Get())) 
        {
            return pCom;
        }
    }

    return nullptr;
}
