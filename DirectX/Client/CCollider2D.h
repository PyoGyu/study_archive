#pragma once
#include "Component.h"
#include <functional>

class CScript;

class CCollider2D :
    public Component
{
public:
    class OverlapDelegate
    {
    private:
        struct tBinding
        {
            CScript* Script;
            std::function<void(CCollider2D*)> Callback;
        };

        CCollider2D* m_Collider;
        vector<tBinding>    m_vecBinding;

        explicit OverlapDelegate(CCollider2D* _Collider);
        void Broadcast(CCollider2D* _Other);

        friend class CCollider2D;

    public:
        template<typename T, typename U>
        void AddDynamic(T* _Script, void (U::* _Func)(CCollider2D*))
        {
            if (nullptr == _Script || nullptr == _Func || nullptr == m_Collider->GetOwner()
                || _Script->GetOwner() != m_Collider->GetOwner())
                return;

            for (const tBinding& binding : m_vecBinding)
            {
                if (binding.Script == _Script)
                    return;
            }

            m_vecBinding.push_back({ _Script, [_Script, _Func](CCollider2D* _Other)
            {
                (_Script->*_Func)(_Other);
            } });
        }
    };

private:
    Vec2    m_Scale;
    Matrix  m_matWorld;
    UINT    m_CollisionCount;

public:
    OverlapDelegate OnBeginOverlap;
    OverlapDelegate OnOverlap;
    OverlapDelegate OnEndOverlap;

    GET_SET(Vec2, Scale);
    GET(UINT, CollisionCount);

public:
    virtual void FinalTick() override;

    virtual void BeginOverlap(CCollider2D* _Other);
    virtual void Overlap(CCollider2D* _Other);
    virtual void EndOverlap(CCollider2D* _Other);

public:
    CCollider2D();
    virtual ~CCollider2D();

    friend class CollisionMgr;
};

