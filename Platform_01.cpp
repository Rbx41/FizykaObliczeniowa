#include "Platform_01.h"

#include "core/Application.h"
#include "core/transform/TransformComponent.h"
// graphics
#include "core/graphics/RenderEngine.h"
#include "core/graphics/GraphicsComponent.h"
#include "core/graphics/FileModel.h"
// physics
#include "core/physics/PhysicsComponent.h"
#include "core/physics/PhysicsEngine.h"
#include "core/physics/Physical.h"
#include "core/physics/Particle.h"
// collision
#include "core/collision/CollisionEngine.h"
#include "core/collision/AABBCollider.h"

Platform::Platform(
  float x_, float y_, float z_,
  float vx_, float vy_, float vz_,
  float rx_, float ry_, float rz_
)
{
  Application::RegisterGameObject(this);
  // Box from file
  // Transform component
  TransformComponent *trnCom = new TransformComponent(
    glm::vec3(x_, y_, z_),
    glm::vec3(rx_, ry_, rz_)
  );
  this->AddComponent(trnCom);
  
  // Graphics component
  Material *copper = new UniformMaterial(UniformMaterial::GOLD);
  GraphicsComponent *grpCom = new GraphicsComponent;
  FileModel* fModel = new FileModel(
    "../models/box.blend",
    copper
  );
  grpCom->SetGraphical(fModel);
  RenderEngine::RegisterComponent(grpCom);
  this->AddComponent(grpCom);
  
  //Physics component
  PhysicsComponent* phyCom =
    new PhysicsComponent(PCT_PARTICLE);
  Particle* phy = new Particle(
    rx_ * ry_ * rz_, // mass
    {x_, y_, z_}, // initial position
    {vx_, vy_, vz_} // initial velocity
  );
  //phy->SetInfMass();
  phy->SetMass(1);


  phyCom->SetPhysical(phy);
  PhysicsEngine::RegisterComponent(phyCom);
  this->AddComponent(phyCom);

  // Collision component
  CollisionComponent* colCom =
    new CollisionComponent(CCT_AABB);
  Collider* col = new AABBCollider(
    {x_, y_, z_}, // position
    rx_, ry_, rz_ // radi
  );
  colCom->SetCollider(col);
  CollisionEngine::RegisterComponent(colCom);
  this->AddComponent(colCom);
  
}

void Platform::UserUpdate(float dt_)
{}
