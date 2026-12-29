#pragma once

#define SINGLE(ClassType) private: \
							ClassType();\
							ClassType(const ClassType& _Other) = delete;\
							~ClassType();\
						public: \
							static ClassType* GetInst()\
								{\
									static ClassType mgr;\
									return &mgr;\
								}\
							void operator=(const ClassType& _Other) = delete;




#define GET(Type, MemName) Type Get##MemName() const { return m_##MemName; }
#define SET(Type, MemName) void Set##MemName(Type _##MemName) { m_##MemName = _##MemName; }
#define GET_SET(Type, MemName) GET(Type, MemName) SET(Type, MemName)

#define MAX_LAYER 32
#define MONSTER_LAYER 2

typedef Vector2 Vec2;
typedef Vector3 Vec3;
typedef Vector4 Vec4;