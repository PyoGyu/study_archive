#pragma once

class Entity
{
private:
	static UINT g_NextID;
	GUID		m_GUID;
	const UINT	m_ID;
	int			m_RefCount;		//참조 카운터, 1 이상이면 사용중, 0 이면 어디서도 이 클래스 사용 안함 -> 삭제
	wstring		m_Name;

public:
	GET(UINT, ID);
	GET(GUID, GUID);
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
	Entity(const Entity& _Other);
	virtual ~Entity();

	// Ptr 탬플릿으로 제작되는 모든 클래스들은 private까지 접근 가능
	template<typename T>
	friend class Ptr;
	friend class AssetFile;
	friend class AssetMgr;
};
