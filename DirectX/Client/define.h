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