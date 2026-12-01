#include <iostream>
using namespace std;

// 부모 역할로 설계된 클래스는 반드시 소멸자에 virtual 키워드로 붙여줘야 한다. 
// 가상 소멸자
class AA
{
public:
	AA() {}
	~AA() { cout << "A" << endl; }
};

class BB : public AA
{
public:
	BB() {}
	~BB() { cout << "B" << endl; }
};

int main()
{
	BB* pBB = new BB;
	delete pBB;

	return 0;
}