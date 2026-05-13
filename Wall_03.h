#ifndef WALL_H
#define WALL_H

#include "core/GameObject.h"

class Wall : public GameObject
{
public:
  enum WallType {FLOOR, LEFT, RIGHT, FRONT, REAR};
  WallType wallType;
  float r;

  Wall(
    WallType wallType_ = FLOOR,
    float r_ = 0.f
  );
  virtual void UserUpdate(float dt_);
};

#endif
