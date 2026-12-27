#include "pch.h"
#include "PlayerIdleState.h"

#include "Object.h"
#include "CStateMachine.h"
#include "CPlayerScript.h"

PlayerIdleState::PlayerIdleState()
{
}

PlayerIdleState::~PlayerIdleState()
{
}

void PlayerIdleState::PlayFlipbook()
{
	PLAYER_DIR Dir = GetOwnerObject()->GetComponent<CPlayerScript>()->GetDir();

	// 0 ~ 3번 : Idle
	UINT Idx = (UINT)Dir;
	GetOwnerObject()->GetComponent<CFlipbookRender>()->Play(Idx, 5.f);
}

void PlayerIdleState::Enter()
{
	PlayFlipbook();
}

void PlayerIdleState::Tick()
{
	if (CPlayerScript::GetMoveDir() != Vec3(0.f, 0.f, 0.f))
	{
		GetOwner()->ChangeState(STATE_TYPE::MOVE);
		return;
	}

	PlayFlipbook();
}

void PlayerIdleState::Exit()
{
}
