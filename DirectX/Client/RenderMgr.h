#pragma once

#include "CCamera.h"

class RenderMgr
{
	SINGLE(RenderMgr);
private:
	Ptr<Object>				m_DebugObject;
	Ptr<class AMesh>		m_DebugMesh[(UINT)DEBUG_SHAPE::END];

	struct tDebugShape
	{
		DEBUG_SHAPE Shape;
		Matrix matWorld;
		Vec4 vColor;
		float fRemainTime;
	};

	vector<tDebugShape>			m_vecDebugShape;
	vector<Ptr<CCamera>>		m_vecCam; // 레벨에 존재하는 카메라들

public: 
	void DrawDebugShape(DEBUG_SHAPE _Shape, const Matrix& _World, const Vec4& _Color, float _Duration = 0.f);
	void RegisterCamera(UINT _Priority, Ptr<CCamera> _Cam);

public:
	void Init();
	void Progress();	

public:
	void render_player();
	void render_editor();
	void render_debug();
};

