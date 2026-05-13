#ifndef PLATFORM_H
#define PLATFORM_H

#include "core/GameObject.h"
#include "core/Application.h"
#include <SDL2/SDL.h>

class Platform : public GameObject
{
public:
  Platform(
    float x_ = 0.f, float y_ = 1.f, float z_ = 0.f,
    float vx_ = 1.f, float vy_ = 0.f, float vz_ = -1.f,
    float rx_ = 1.f, float ry_ = 1.f, float rz_ = 1.f
  );
  virtual void UserUpdate(float dt_);
};

#endif
