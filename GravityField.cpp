#include "GravityField.h"
#include "core/Application.h"
#include "core/transform/TransformComponent.h"
#include <SDL2/SDL.h>
#include "core/physics/PhysicsEngine.h"
#include "core/physics/ConstantForceField.h"
#include "core/collision/CollisionEngine.h"
#include "core/collision/SphereCollider.h"

GravityField::GravityField()
{
   // Gravity field
  Application::RegisterGameObject(this);
  // Transform component
  TransformComponent* trnCom =
    new TransformComponent;
  this->AddComponent(trnCom);
  // Physics component
  PhysicsComponent* phyCom = new PhysicsComponent(PCT_FORCE_FIELD);
  Physical* gForce = new ConstantForceField();
  phyCom->SetPhysical(gForce);
  PhysicsEngine::RegisterComponent(phyCom);
  this->AddComponent(phyCom);
  // Collision component
  CollisionComponent* colCom =
    new CollisionComponent(CCT_SPHERE);
  Collider* col = new SphereCollider(
    {0.f, 0.f, 0.f}, // positions
    1000.f // radius
  );
  colCom->SetCollider(col);
  CollisionEngine::RegisterComponent(colCom);
  this->AddComponent(colCom);
}

void GravityField::UserUpdate(float dt_)
{}
