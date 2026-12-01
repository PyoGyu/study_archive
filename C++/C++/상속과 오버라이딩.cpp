#include <iostream>

using namespace std;

// 상속과 오버라이딩

class Unit
{
private:
	float m_CurHP;
	float m_MaxHP;
	float m_MoveSpeed;
	float m_JumpSpeed;

public:
	// 가상함수 : 자식쪽에서 오버라이딩 했을 때 부모 포인터로 해당 기능을 사용할 수 있도록 하기 위해
	virtual void Attack() {	cout << "Unit 공격" << endl; }
	void jump()	{	cout << m_JumpSpeed << " 속도로 점프" << endl; }
	void Move()	{	cout << m_MoveSpeed << " 속도로 이동" << endl; }

public:
	Unit()
		: m_CurHP(10.f)
		, m_MaxHP(10.0f)
		, m_MoveSpeed(2.f)
		, m_JumpSpeed(1.5f)
	{}

	Unit(float _MaxHP, float _MoveSpeed, float _JumpSpeed)
		: m_CurHP(_MaxHP)
		, m_MaxHP(_MaxHP)
		, m_MoveSpeed(_MoveSpeed)
		, m_JumpSpeed(_JumpSpeed)
	{
	}
};

class Player : public Unit
{
private:
	char	m_ClassName[50];

public:
	// 부모클래스인 Unit 에 구현되어있는 Attack 멤버함수를 자식인 Player 에서 재정의
	void Attack() { cout << "Player 공격" << endl; }

public:
	Player()
		: Unit(30.f, 4.f, 2.f)
		, m_ClassName{}
	{}

	Player(const char* _ClassName)
		: Unit(30.f, 4.f, 2.f)
		, m_ClassName{ }
	{
		strcpy_s(m_ClassName, 50, _ClassName);
	}
};



int main()
{
	Unit unit;
	unit.Move();

	Player myChr("warrior");
	myChr.Move();
	myChr.Attack();
	
	// Unit::Attack()과 player에서 재정의(오버라이딩)한 Player::Attack()
	// 중에서 Player 에 오버라이딩한 Attack 이 실행된다. 
	// Unit 에 구현된 Attack을 굳이 사용하고 싶으면 Unit::Attack() 으로 여전히 호출 가능
	myChr.Unit::Attack();

	// 오버라이딩 이유?
	// 부모쪽에 있는 기능을 물려받았을때, 일부분 자식에서 다시 구현하고 싶은게 있다면
	// 부모에서 제공하는 함수를 자식에서 재정의하기 위해서


	Unit* pUnit = nullptr;

	pUnit = &unit;
	pUnit->Attack();

	pUnit = &myChr;
	pUnit->Attack();

	unit.Attack();
	myChr.Attack();

	return 0;
}