#include "CArray.h"

class CTest
{
private :
	int m_Test;
	char m_c;

public:
	// 대입 연산자
	void operator=(const CTest& _Other)
	{
		m_Test = _Other.m_Test;
		m_c = _Other.m_c;
	}

public:
	CTest() : m_Test(0), m_c(0) {}
	CTest(int _i) : m_Test(_i), m_c(0) {}

	// Default 복사 생성자
	// 컴파일러에 의해서 자동으로 생성됨. 
	CTest(const CTest& _Other) : m_Test(_Other.m_Test), m_c(_Other.m_c) {}

	~CTest() {}
};


int main()
{
	// 클래스 문법
	// 복사 생성자, 대입 연산자
	CTest t1;
	CTest t2(10);
	CTest t3(t2); // 복사 생성자를 이용해서 초기화
	t1 = t3; // 대입 연산자를 이용해서 복자 받음

	CTest t4(t3); // 복사 생성자(초기화)
	CTest t5 = t4; //이것도 초기화 복사 생성자 호출됨
	CTest t6; // 기본 생성자
	t6 = t5; // 대입 연산자


	CArray<int> arr;

	arr.Push_back(1);
	arr.Push_back(2);
	arr.Push_back(3);

	CArray<int>::iterator iter = arr.begin();

	++iter;
	++(++iter); // 이터레이터의 증감은 오퍼레이터 멤버함수 이기때문에 반환값으로 iterator 타입으로 줘야 됨

	iter++;

	CArray<int>::iterator iter1 = arr.begin();
	CArray<int>::iterator iter2 = arr.begin();

	// iter2의 경우, 연산 순서가 가장 늦은것이 아니라, 먼저 수행됏지만, 
	// 아직 수행 안된척 복사본을 반환시켜서 후위연산자 느낌을 만듬
	int Data = (*iter1 + *(iter2++));
	Data = *iter2;

	//operator -- 전위, 후위 
	Data = *(--iter2);

	Data = *(++iter2);
	Data = (*iter1 + *(iter2--));
	Data = *iter2;

	int a = 1;
	++(++a);

	a = 100;
	int b = 100;
	int c = a + b;


	return 0;
}