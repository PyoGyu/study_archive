#include <iostream>
using namespace std;

// 부모 역할로 설계된 클래스는 반드시 소멸자에 virtual 키워드로 붙여줘야 한다. 
// 가상 소멸자
class AA
{
public:
	AA() {}
	virtual ~AA() { cout << "AA 소멸자 호출 됨" << endl;	}
};

class BB : public AA
{
public:
	BB() {}
	~BB() { cout << "BB 소멸자 호출 됨" << endl; }
};

int main()
{
	// 지역변수
	//AA a;
	//BB b;

	AA* pAA = new BB;

	return 0;
}