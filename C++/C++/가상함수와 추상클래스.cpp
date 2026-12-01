
// 객체지향 특징
// 1. 캡슐화
// 2. 은닉성
// 3. 상속
// 4. 다형성(Virtual)
// 5. 추상화 (객체화가 불가능한 클래스, 상속 목적)


class Parent
{
private:
	// <-- 가상함수 테이블 포인터
	int m_parent;
	

public:
	virtual void Pure() = 0; // 순수 가상함수

	virtual void Attack()
	{

	}
};

class Child : public Parent
{
private:
	int m_child;

public:
	// 자식 클래스에서 부모쪽에 있는 가상함수를 재정의 할때
	// , virtual, override를 붙여서 부모쪽에 있는 함수를 재정의함을 명시적으로 보여주는게 좋다. 
	// override 가 없으면, 부모쪽에 존재하지 않는 함수를 자식에서 새롭게 추가했고
	// , 다시 상속받아갈 자식들이 오버라이딩 할것을 예상해서 추가한 가상함수로 오해할 여지가 있다. 
	virtual void Attack() override
	{
		Parent::Attack();

		// 추가 구현
	}

	virtual void Pure()
	{

	}
};




int main()
{
	// 순수 가상함수를 가지고 있기 때문에, 상속 용도로만 사용할 추상 클래스 취급
	//Parent parent; 

	// Parent 를 상속받고, Parent 에 선언한 순수가상함수를 child 에서는 구현했기 때문에, 구체성을 사짐
	Child child; 

	Parent* pParent = &child;

	pParent->Attack();

	int Size = sizeof(Parent);
	Size = sizeof(Child);

	return 0;
}