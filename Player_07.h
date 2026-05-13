#ifndef PLAYER_H
#define PLAYER_H

#include "core/Application.h"
#include "core/transform/TransformComponent.h"
// graphics
#include "core/graphics/RenderEngine.h"
#include "core/graphics/GraphicsComponent.h"
#include "core/graphics/FileModel.h"
#include "core/graphics/View.h"
#include "core/graphics/Box.h"
#include "core/graphics/ParticleEmitterModel.h"
// physics
#include "core/physics/PhysicsComponent.h"
#include "core/physics/PhysicsEngine.h"
#include "core/physics/Physical.h"
#include "core/physics/Particle.h"
#include "core/physics/PSEmitter.h"
#include "core/physics/PSGenerators.h"
#include "core/physics/PSForces.h"

// collision
#include "core/collision/CollisionEngine.h"
#include "core/collision/SphereCollider.h"
// SDL2
#include <SDL2/SDL.h>

class Player : public GameObject
{
private:
  unsigned int left;
  unsigned int right;
  unsigned int jump;
  Particle* particle;
  View* view;
  TransformComponent* transform;
  PSEmitter* emitter;

public:
  Player(
    float x_ = 0.f, float y_ = 1.f, float z_ = 0.f,
    float vx_ = 0.f, float vy_ = 0.f, float vz_ = 0.f,
    float r_ = 1.f,
    unsigned int left_ = SDL_SCANCODE_LEFT,
    unsigned int right_ = SDL_SCANCODE_RIGHT,
    unsigned int jump_ = SDL_SCANCODE_SPACE
  );
  virtual void UserUpdate(float dt_);
};

#endif
