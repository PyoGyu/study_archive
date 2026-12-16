#pragma once

#include "CCamera.h"

class RenderMgr
{
	SINGLE(RenderMgr);
private:
	vector<Ptr<CCamera>>		m_vecCam; // 레벨에 존재하는 카메라들

public: 
	void RegisterCamera(UINT _Priority, Ptr<CCamera> _Cam);

public:
	void Init();
	void Progress();	

public:
	void render_player();
	void render_editor();
};

