#pragma once
#include "CScript.h"

class CPlayerScript :
    public CScript
{
private:
    PLAYER_DIR          m_Dir;
    list<PLAYER_DIR>    m_PressedDir;

public:
    GET(PLAYER_DIR, Dir);

public:
    virtual void Tick() override;
    static Vec3 GetMoveDir();

private:
    void UpdateDir();

public:
    CPlayerScript();
    virtual ~CPlayerScript();
};

