#ifndef GRAVITY_FIELD_HPP
#define GRAVITY_FIELD_HPP

#include "core/GameObject.h"

class GravityField : public GameObject
{
public:
  GravityField();
  virtual void UserUpdate(float dt_);
};

#endif
