#pragma once

#define SINGLETON(ClassName) public:\
								inline static ClassName* GetCore()\
								{\
									static ClassName core;\
									return &core;\
								}\
								private:\
										ClassName() {}

// 매크로 구문 작성 시 `\`로 줄 바꿈(아래 코드와 이어진다)을 만들 수 있는데 여백(띄어쓰기)도 문자로 취급해,
// 있으면 오류가 나고 주석도 중간에 끼면 안됨.

// 실글톤 패턴
class CCore
{
	SINGLETON(CCore);
};

