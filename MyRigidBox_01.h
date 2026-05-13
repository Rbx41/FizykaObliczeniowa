#ifndef MY_RIGID_BOX_H
#define MY_RIGID_BOX_H

#include "core/GameObject.h"

class  MyRigidBox : public GameObject
{
public:
    MyRigidBox();
    virtual void UserUpdate(float dt_);
};

#endif
