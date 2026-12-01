
// 정적 멤버 변수
// 정저 멤버 함수

class MyClass
{
private:
	static int m_Static;
public:
	int m_I;
	float m_F;

public:
	// 일반 멤버함수
	// int GetStatic() { return m_Static; }

	// 정적 멤버함수 - 객체 없이 호출가능
	// 일반 멤버에 접근이 불가능
	// 정적 멤버에는 접근이 가능, 정적 멤버함수가 선언된 Private 에 접근 가능
	static int GetStatic() { return m_Static; }

public:
	MyClass()
		: m_I(0)
		, m_F(0.f)
	{}
};

int MyClass::m_Static = 0;

void TestFunc()
{
	//정적변수 -> 데이터 영역
	static int i = 0;

	int local = 0;
}


int main()
{
	TestFunc();

	MyClass my1;
	MyClass my2;
	MyClass my3;

	my1.m_I = 10;
	my2.m_I = 20;

	// 정적 멤버함수는 객체없이 호출 가능
	MyClass::GetStatic();

	// 정적 멤버변수는 특정 객체 안에 들어있는게 아니라, 자료형을 통 틀어서 딱 1개만 데이터 영역에 존재
	//MyClass::m_Static; 정적 멤버변수가  public이면 이렇게도 가능 

	// 일반 멤버변수는 객체 안에 들어있다. 클래스 범위로 접근하는게 말이 안된다. 
	// MyClass::m_I;

	return 0;
}