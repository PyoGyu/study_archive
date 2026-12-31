#pragma once

// 키 상태
enum class KEY_STATE
{
	PRESSED,	// 막 누른 상태
	DOWN,		// 꾹 누르고 있는 상태
	RELEASED,	// 막 뗀 상태
	NONE,		// 눌리지 않았고 이전에도 누른적 없는 상태
};

// 키 종류
enum class KEY
{
	Q,
	W,
	E,
	R,
	T,
	Y,
	U,
	I,
	O,
	P,

	A,
	S,
	D,
	F,
	G,
	H,
	J,
	K,
	L,

	Z,
	X,
	C,
	V,
	B,
	N,
	M,

	_1,
	_2,
	_3,
	_4,
	_5,
	_6,
	_7,
	_8,
	_9,
	_0,

	LBTN,
	RBTN,

	SPACE,
	ENTER,
	ESC,
	LSHIFT,
	LALT,
	LCTRL,

	F1,
	F2,
	F3,
	F4,

	INSERT,
	HOME,
	END,

	LEFT,
	RIGHT,
	UP,
	DOWN,

	KEY_END // 총 개수 (마지막 값에서 한칸 다음이니까 딱 값의 개수랑 같음 )
};

// 상수버퍼 종류
enum class CB_TYPE
{
	TRANSFORM,  // 오브젝트의 위치정보를 b0 에 전달하는 용도
	MATERIAL,	// 재질의 계수(Diff, spec, roughness, ScalarParameter) b1 레지스터에 전달하는 상수버퍼

	END,
};

enum class ASSET_TYPE
{
	MESH,
	GRAPHICSHADER,
	TEXTURE,
	MATERIAL,
	SPRITE,
	FLIPBOOK,
	SOUND,
	LEVEL,
	TILEMAP,

	END,
};


enum class COMPONENT_TYPE
{
	TRANSFORM,
	CAMERA,
	COLLIDER2D,

	MESH_RENDER,
	SPRITE_RENDER,
	FLIPBOOK_RENDER,
	TILE_RENDER,
	PARTICLE_RENDER,

	SCRIPT, // 개발자가 직접 만들어야할 기능

	END,
};

// 상태머신이 관리하는 상태 종류
enum class STATE_TYPE
{
	IDLE,
	MOVE,

	END,
};

enum class DIR
{
	RIGHT,
	UP,
	FRONT,
};

enum class RS_TYPE
{
	CULL_BACK,  // 반시계 렌더링 x
	CULL_FRONT, // 시계 렌더링 x
	WIRE_FRAME, // 정점 사이의 직선만 렌더링 함
	CULL_NONE,  // 컬링을 안함(시계, 반시계 모두 렌더링 한다.)

	END,
};

enum class BS_TYPE
{
	DEFAULT,	// (Src x 1) + (Dest x 0)
	ALPHABLEND, // (SrcRGB x SrcA) + DestRGB x (1 - SrcA)
	ONE_ONE,    // (SrcRGB x 1) + (Dest x 1)

	END,
};

enum class DEBUG_SHAPE
{
	CIRCLE,
	RECT,
	SPHERE,
	CUBE,

	END,
};

enum class DS_TYPE
{
	LESS,
	GREATER,
	LESS_EQUAL,
	NO_TEST,
	NO_WRITE,
	NO_TEST_NO_WRITE,

	END,
};


enum class SCALAR_PARAM
{
	INT_0,
	INT_1,
	INT_2,
	INT_3,

	FLOAT_0,
	FLOAT_1,
	FLOAT_2,
	FLOAT_3,

	VEC2_0,
	VEC2_1,
	VEC2_2,
	VEC2_3,

	VEC4_0,
	VEC4_1,
	VEC4_2,
	VEC4_3,

	MAT_0,
	MAT_1,
};


enum class TEX_PARAM
{
	TEX_0,
	TEX_1,
	TEX_2,
	TEX_3,
	TEX_4,
	TEX_5,
	TEX_6,
	TEX_7,

	TEX_END,
};

enum class TASK_TYPE
{
	CREATE_OBJECT,
	DELETE_OBJECT,
	LEVEL_CHANGE,
	ADD_CHILD,
	DISCONNECT_CHILD,

	END,
};

enum class RENDER_DOMAIN
{
	DOMAIN_OPAQUE,		// 완전 불투명
	DOMAIN_MASK,		// 불투명 or 투명 Alpha 가 1 or 0
	DOMAIN_TRANSPARENT, // 반투명
};