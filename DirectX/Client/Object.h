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


        Object*                 m_Parent;  // 부모 오브젝트를 가리킴
        vector<Ptr<Object>>     m_vecChild;  // 자식 오브젝트들을 가리킴

        bool                    m_Dead;
        int                     m_LayerIdx;  // -1이면 아직 아무 layer에도 속하지 않았다는 뜻 ( 0 ~ 31 )


    public:
        void Begin();
        void Tick();
        void FinalTick();

        void Render();
        void AddComponent(Ptr<Component> _Com);

        const vector<Ptr<Component>>& GetComponents() const { return m_vecCom; }
        Ptr<Component> GetComponent(COMPONENT_TYPE _Type) const;
        Ptr<CTransform> Transform() const { return m_Trans; }
        Ptr<CRender> GetRender() const { return m_Render; }
        Ptr<Object> GetParent() const { return m_Parent; }
    
        template<typename T>
        Ptr<T> GetComponent();

        void AddChild(Ptr<Object> _Object);
        const vector<Ptr<Object>>& GetChild() { return m_vecChild; }
        bool IsRender();

        GET(int, LayerIdx);

        bool IsDead() const { return m_Dead; }

private:
    void MarkDead();
    void SetLayerIdx(int _Idx) { m_LayerIdx = _Idx; }

public:
    Object();
    virtual ~Object();

    friend class Layer;
    friend class TaskMgr;
    friend class LevelFile;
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

    // 스크립트는 따로 관리되므로 이어서 찾는다
    for (size_t i = 0; i < m_vecScripts.size(); ++i)
    {
        if (pCom = dynamic_cast<T*>(m_vecScripts[i].Get()))
        {
            return pCom;
        }
    }

    return nullptr;
}
bool IsValid(Ptr<Object>& _Object);
