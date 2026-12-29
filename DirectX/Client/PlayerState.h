#pragma once
#include "State.h"

class Idle :
    public State
{
public:
    virtual void Enter() override;
    virtual void Tick() override;
    virtual void Exit() override;

public:
    Idle();
    virtual ~Idle();
};

enum class PLAYER_DIR;

class Move :
    public State
{
public:
    static Vec2 GetInputAxis();
    static PLAYER_DIR GetInputDir(Vec2 _Axis);

private:
    void MovePlayer(bool _PlayMotion);

public:
    virtual void Enter() override;
    virtual void Tick() override;
    virtual void Exit() override;

public:
    Move();
    virtual ~Move();
};
