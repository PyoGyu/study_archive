
class CTest
{
private:
	float m_f;

public:
	void SetFloat(float _F) { m_f = _F; }
	float GetFloat() { return m_f; }

public:
	CTest() : m_f(0.f) { }
	~CTest() { }
};


int main()
{
	// 포인터와 멤버함수
	CTest t;

	// private 멤버에 직접 접근이 불가능하기 때문에
	// public으로 공개된 멤버함수를 이용해서 값을 세팅해주거나, 가져오고 있는 상황
	t.SetFloat(10.f);
	t.GetFloat();

	// 멤버함수 : 클래스 전용 함수, 호출자 (클래스의 객체)가 필요하다. 
	// 전역함수 : 호출자가 필요없다. 

	CTest t1;
	CTest t2;
	// 포인를 이용해서 멤버함수 호출할 경우 주의점
	// 포인터가 가리키는 객체가 곧 멤버함수를 호출하는 호출객체
	// 포인터가 nullptr 인 상태에서 멤버함수를 호출하는 경우가 있기 때문에 주의해야 한다. 
	CTest* pTest = nullptr;

	pTest = &t;
	pTest->SetFloat(10);

	pTest = &t1;
	pTest->SetFloat(10);

	pTest = &t2;
	pTest->SetFloat(10); 

	//pTest = nullptr;
	//pTest->SetFloat(10);

	return 0;
}