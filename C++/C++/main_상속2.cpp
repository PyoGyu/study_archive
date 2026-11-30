#include <iostream>

using namespace std;

class AA
{
public :
	~AA() 
	{
		cout << "AA 소멸자 호출" << endl;
	}

};

class BB : public AA
{
public : 
	// 초기화 순서는 부모에서 자식순으로 
	// 소멸자 호출 순서는 자식에서 부모순으로 진행된다. 
	~BB() 
	{
		cout << "BB 소멸자 호출" << endl;

		//AA::~AA(); // 컴파일러에 의해서 자동으로 부모쪽 소멸자 호출 구문이 추가된다. 
		// 소멸자는 직접 추가하면 두번 호출됨. (생성자는 추가하면 자동으로 추가가 안되는데 소멸자는 아님)
	}
};



int main()
{
	//AA a;
	BB b;

	return 0;
}