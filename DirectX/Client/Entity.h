#pragma once

class Entity
{
private:
	int			m_RefCount;		//참조 카운터, 1 이상이면 사용중, 0 이면 어디서도 이 클래스 사용 안함 -> 삭제
	wstring		m_Name;

public:
	GET_SET(wstring, Name)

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

public:	
	//virtual void Tick();
	//virtual void Render(HDC _dc);

public:
	Entity();
	virtual ~Entity();

	// Ptr 탬플릿으로 제작되는 모든 클래스들은 private까지 접근 가능
	template<typename T>
	friend class Ptr;
};



/*

enum class SHAPE
{
	RECT,
	CIRCLE,
};


class Entity
{
private:
	int		m_RefCount;		//참조 카운터, 1 이상이면 사용중, 0 이면 어디서도 이 클래스 사용 안함 -> 삭제
	Vec2	m_Pos;			// 객체의 픽셀 위치
	Vec2	m_Scale;		// 객체의 가로 세로 크기
	SHAPE	m_Shape;

public:
	void SetPos(Vec2 _Pos) { m_Pos = _Pos; }
	void SetScale(Vec2 _Scale) { m_Scale = _Scale; }
	Vec2 GetPos() { return m_Pos; }
	Vec2 GetScale() { return m_Scale; }
	//GET_SET(Vec2, Pos);
	//GET_SET(Vec2, Scale);
	//GET_SET(SHAPE, Shape);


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

public:
	virtual void Tick();
	virtual void Render(HDC _dc);

public:
	Entity();
	virtual ~Entity();
};
*/