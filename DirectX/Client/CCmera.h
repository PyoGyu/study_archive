#pragma once
#include "Component.h"
class CCmera :
    public Component
{
private:

public:
    virtual void FinalTick();

public:
    CCmera();
    virtual ~CCmera();
};

