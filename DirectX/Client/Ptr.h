#pragma once

// 스마트 포인터 - 실제 포인터 자료형은 아니지만, 포인터를 흉내내는 클래스
template<typename T>
class Ptr
{
private:
	T* m_Ptr;

public:
	T* Get() const { return m_Ptr; }
	T** GetAdressOf() const { return &m_Ptr; }

	T* operator->()	const { return m_Ptr;	}

	void operator=(T* _Ptr)
	{
		if (nullptr != m_Ptr)
		{
			m_Ptr->Release();
		}

		m_Ptr = _Ptr;

		if (nullptr != m_Ptr)
		{
			m_Ptr->AddRef();
		}
	}

	void operator=(const Ptr<T>& _Other)
	{
		if (nullptr != m_Ptr)
		{
			m_Ptr->Release();
		}

		m_Ptr = _Other.m_Ptr;

		if (nullptr != m_Ptr)
		{
			m_Ptr->AddRef();
		}
	}

	bool operator==(T* _Ptr) { return m_Ptr == _Ptr; }
	bool operator!=(T* _Ptr) { return m_Ptr != _Ptr; }
	bool operator==(const Ptr<T>& _Other) { return m_Ptr == _Other.m_Ptr; }
	bool operator!=(const Ptr<T>& _Other) { return m_Ptr != _Other.m_Ptr; }


public:
	Ptr() 
		: m_Ptr(nullptr)
	{}

	Ptr(T* _Ptr) 
		: m_Ptr(_Ptr) 
	{
		if (nullptr != m_Ptr)
		{
			m_Ptr->AddRef();
		}
	}

	Ptr(const Ptr<T>& _Other)
		:m_Ptr(_Other.m_Ptr)
	{
		if (nullptr != m_Ptr)
		{
			m_Ptr->AddRef();
		}
	}

	~Ptr()
	{
		if (nullptr != m_Ptr)
		{
			m_Ptr->Release();
		}
	}
};

template<typename T>
bool operator == (void* _Ptr, const Ptr<T>& _SmtPtr)
{
	return _Ptr == _SmtPtr.Get();
}

template<typename T>
bool operator != (void* _Ptr, const Ptr<T>& _SmtPtr)
{
	return _Ptr != _SmtPtr.Get();
}