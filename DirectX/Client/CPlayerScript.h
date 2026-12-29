#pragma once
#include "CScript.h"

// 플레이어가 바라보는 방향, 플립북 등록 순서(S, W, N, E)와 같아야 한다
enum class PLAYER_DIR
{
    SOUTH,
    WEST,
    NORTH,
    EAST,

    END,
};

class CPlayerScript :
    public CScript
{
private:
    PLAYER_DIR      m_MoveDir;
    float           m_MoveSpeed;

public:
    GET_SET(PLAYER_DIR, MoveDir);
    GET_SET(float, MoveSpeed);

public:
    virtual void Begin() override;
    virtual void Tick() override;
    virtual void BeginOverlap(CCollider2D* _Other) override;

public:
    CPlayerScript();
    virtual ~CPlayerScript();
};
