#pragma once
#include "Entity.h"


class CircleEntity : public Entity
{

public :
	//void Tick() override;
	void Render(HDC _dc) override;

	CircleEntity();
	~CircleEntity();
};

// Ellipse