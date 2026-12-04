#pragma once
#include "Entity.h"

class CircleEntity : public Entity
{
private:
	int		m_RefCount;
	Vec2	m_Pos;
	Vec2	m_Scale;

public:
	GET_SET(Vec2, Pos);
	GET_SET(Vec2, Scale);

private:
	void AddRef() { ++m_RefCount; }
	void Release()
	{
		--m_RefCount;

		if (0 >= m_RefCount)
		{
			delete this;
		}
	}


public :
	void Tick() override;
	void Render(HDC _dc) override;

	CircleEntity();
	~CircleEntity();
};

// Ellipse