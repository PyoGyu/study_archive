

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

	pParent = &c;
	//cChild = &p;

	return 0;
}