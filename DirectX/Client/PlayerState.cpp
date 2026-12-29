#include "pch.h"
#include "PlayerState.h"

#include "Object.h"
#include "CStateMachine.h"
#include "CPlayerScript.h"

// ====
// Idle
// ====
Idle::Idle()
{
}

Idle::~Idle()
{
}

void Idle::Enter()
{
	PLAYER_DIR Dir = GetOwnerObject()->GetComponent<CPlayerScript>()->GetMoveDir();

	// 0 ~ 3번 : Idle
	GetOwnerObject()->GetComponent<CFlipbookRender>()->Play((UINT)Dir, 5.f);
}

void Idle::Tick()
{
	if (Move::GetInputAxis() != Vec2(0.f, 0.f))
		GetOwner()->ChangeState(STATE_TYPE::MOVE);
}

void Idle::Exit()
{
}

// ====
// Move
// ====
Move::Move()
{
}

Move::~Move()
{
}

// 방향키 입력을 축으로 변환, 입력이 없거나 서로 상쇄되면 (0, 0)
Vec2 Move::GetInputAxis()
{
	Vec2 vAxis = Vec2(0.f, 0.f);

	if (KEY_DOWN(KEY::UP))
		vAxis.y += 1.f;
	if (KEY_DOWN(KEY::DOWN))
		vAxis.y -= 1.f;
	if (KEY_DOWN(KEY::LEFT))
		vAxis.x -= 1.f;
	if (KEY_DOWN(KEY::RIGHT))
		vAxis.x += 1.f;

	return vAxis;
}

// 입력 축을 바라볼 방향으로 변환, 대각선이면 좌우를 우선한다
PLAYER_DIR Move::GetInputDir(Vec2 _Axis)
{
	if (_Axis.x < 0.f)
		return PLAYER_DIR::WEST;
	if (_Axis.x > 0.f)
		return PLAYER_DIR::EAST;
	if (_Axis.y > 0.f)
		return PLAYER_DIR::NORTH;

	return PLAYER_DIR::SOUTH;
}

// 입력 방향으로 플레이어를 이동시킨다
// _PlayMotion 이 true 면 방향이 그대로여도 이동 플립북을 재생한다
void Move::MovePlayer(bool _PlayMotion)
{
	Vec2 vAxis = GetInputAxis();
	if (vAxis == Vec2(0.f, 0.f))
		return;

	Ptr<CPlayerScript> pPlayer = GetOwnerObject()->GetComponent<CPlayerScript>();
	const PLAYER_DIR PrevDir = pPlayer->GetMoveDir();

	// 바라보던 방향의 키를 계속 누르고 있으면, 대각선으로 움직여도 방향을 유지한다
	const bool bKeepDir = (PLAYER_DIR::WEST == PrevDir && vAxis.x < 0.f)
		|| (PLAYER_DIR::EAST == PrevDir && vAxis.x > 0.f)
		|| (PLAYER_DIR::NORTH == PrevDir && vAxis.y > 0.f)
		|| (PLAYER_DIR::SOUTH == PrevDir && vAxis.y < 0.f);
	const PLAYER_DIR Dir = bKeepDir ? PrevDir : GetInputDir(vAxis);
	pPlayer->SetMoveDir(Dir);

	if (_PlayMotion || Dir != PrevDir)
	{
		// 4 ~ 7번 : Move
		UINT Idx = (UINT)PLAYER_DIR::END + (UINT)Dir;
		GetOwnerObject()->GetComponent<CFlipbookRender>()->Play(Idx);
	}

	// 대각선으로 움직여도 속도가 같도록 길이를 1로 맞춘다
	vAxis.Normalize();

	Ptr<CTransform> pTrans = GetOwnerObject()->Transform();
	pTrans->SetLocalPos(pTrans->GetLocalPos() + Vec3(vAxis.x, vAxis.y, 0.f) * pPlayer->GetMoveSpeed() * DT);
}

void Move::Enter()
{
	MovePlayer(true);
}

void Move::Tick()
{
	// 전환한 뒤에는 이 상태의 나머지 코드가 실행되지 않도록 바로 종료한다
	if (GetInputAxis() == Vec2(0.f, 0.f))
	{
		GetOwner()->ChangeState(STATE_TYPE::IDLE);
		return;
	}

	MovePlayer(false);
}

void Move::Exit()
{
}
