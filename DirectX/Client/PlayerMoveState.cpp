#include "pch.h"
#include "PlayerMoveState.h"

#include "Object.h"
#include "CStateMachine.h"
#include "CPlayerScript.h"

PlayerMoveState::PlayerMoveState()
{
}

PlayerMoveState::~PlayerMoveState()
{
}

void PlayerMoveState::PlayFlipbook()
{
	PLAYER_DIR Dir = GetOwnerObject()->GetComponent<CPlayerScript>()->GetDir();

	// 4 ~ 7번 : Move
	UINT Idx = (UINT)PLAYER_DIR::END + (UINT)Dir;
	GetOwnerObject()->GetComponent<CFlipbookRender>()->Play(Idx);
}

void PlayerMoveState::Enter()
{
	PlayFlipbook();
}

void PlayerMoveState::Tick()
{
	Vec3 vDir = CPlayerScript::GetMoveDir();

	// 전환한 뒤에는 이 상태의 나머지 코드가 실행되지 않도록 바로 종료한다
	if (vDir == Vec3(0.f, 0.f, 0.f))
	{
		GetOwner()->ChangeState(STATE_TYPE::IDLE);
		return;
	}

	// 대각선으로 움직여도 속도가 같도록 길이를 1로 맞춘다
	vDir.Normalize();

	Ptr<CTransform> pTrans = GetOwnerObject()->Transform();
	pTrans->SetLocalPos(pTrans->GetLocalPos() + vDir * 100.f * DT);

	// 이동 중에 방향이 바뀌면 플립북도 바뀐다
	PlayFlipbook();
}

void PlayerMoveState::Exit()
{
}
