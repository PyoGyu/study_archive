

class Parent
{
protected:
	int m_P;

public:
	Parent(): m_P(0) {}
	~Parent() {}
};

class Child : public Parent
{
protected:
	int m_C;

public:
	Child() : m_C(0) {}

};

// 상속 + 포인터 섞어쓸 경우
int main()
{
	Parent p;
	Child c;

	Parent* pParent = &p;
	Child* cChild = &c;

	// 부모 타입 포인터로, 부모 클래스를 상속받는 모근 파생(자식)클래스 들의 객체를 가리킬 수 있다. 

	pParent = &c;
	//cChild = &p;

	return 0;
}