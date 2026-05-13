#include "Object.h"
#include <iostream>

void Object::Update(float dt_)
{
  UserUpdate(dt_);
}

void Object::UserUpdate(float dt_)
{}
