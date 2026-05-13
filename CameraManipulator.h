#ifndef CAMERA_MANIPULATOR_H
#define CAMERA_MANIPULATOR_H

#include "core/GameObject.h"
#include "core/Application.h"
#include "core/graphics/View.h"
#include <SDL2/SDL.h>

class CameraManipulator : public GameObject
{
public:
  float ex, ey, ez;
  float px, py, pz;
  float vx, vy, vz;
  unsigned int left, right, forward, backward;
  unsigned int up, down;
  View *view;

  CameraManipulator(
    float ex_ = 0.f, float ey_ = 5.f, float ez_ = 10.f,
    float px_ = 0.f, float py_ = 0.f, float pz_ = 0.f,
    float vx_ = 10.f, float vy_ = 10.f, float vz_ = 10.f,
    unsigned int left_ = SDL_SCANCODE_A,
    unsigned int right_ = SDL_SCANCODE_D,
    unsigned int forward_ = SDL_SCANCODE_W,
    unsigned int backward_ = SDL_SCANCODE_S,
    unsigned int up_ = SDL_SCANCODE_Z,
    unsigned int down_ = SDL_SCANCODE_C
  );

  virtual void UserUpdate(float dt_);

};

#endif
