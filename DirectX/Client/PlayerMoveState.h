#pragma once
#include "State.h"

class PlayerMoveState :
    public State
{
private:
    void PlayFlipbook();    // 바라보는 방향에 맞는 플립북 재생

public:
    virtual void Enter() override;
    virtual void Tick() override;
    virtual void Exit() override;

public:
    PlayerMoveState();
    virtual ~PlayerMoveState();
};
