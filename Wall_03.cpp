#include "Wall_03.h"

#include "core/Application.h"
#include "core/transform/TransformComponent.h"
// graphics
#include "core/graphics/RenderEngine.h"
#include "core/graphics/GraphicsComponent.h"
#include "core/graphics/Plane.h"
// collision
#include "core/collision/CollisionEngine.h"
#include "core/collision/CollisionComponent.h"
#include "core/collision/HalfSpaceCollider.h"
// physics
#include "core/physics/PhysicsComponent.h"
#include "core/physics/PhysicsEngine.h"
#include "core/physics/Physical.h"
#include "core/physics/Particle.h"

Wall::Wall(WallType wallType_, float r_)
  : wallType(wallType_), r(r_)
{
  // Materials
  Material *greenRubber = 
    new UniformMaterial(UniformMaterial::GREEN_RUBBER);
  Material *emerald = 
    new UniformMaterial(UniformMaterial::RUBY);

  Application::RegisterGameObject(this);

  if( wallType == FLOOR )
  {
  
    // Plane
    TransformComponent* trnCom =
      new TransformComponent(
        {0.f, r, 0.f}
      );
    this->AddComponent(trnCom);

    // Graphics component
    GraphicsComponent* grpCom = new GraphicsComponent;
    Plane* pModel = new Plane(
      100, 100, // mx, mz
      1.f, 1.f, // dx, dz
      greenRubber  // uniform mateiral
    );
    grpCom->SetGraphical(pModel);
    RenderEngine::RegisterComponent(grpCom);
    this->AddComponent(grpCom);
    Application::RegisterGameObject(this);

    // Collision component
    CollisionComponent* colCom =
      new CollisionComponent(CCT_HALFSPACE);
    Collider* col = new HalfSpaceCollider(
      {0.f, r, 0.f}, // point 1
      {1.f, r, 0.f}, // point 2
      {1.f, r, -1.f} // point 3
    );
    colCom->SetCollider(col);
    CollisionEngine::RegisterComponent(colCom);
    this->AddComponent(colCom);

    // Physics component
    PhysicsComponent* phyCom =
      new PhysicsComponent(PCT_PARTICLE);
    Particle* phy = new Particle(
      1., // mass
      {0., r, 0.}, // initial position
      {0., 0., 0.} // initial velocity
    );
    phy->SetInfMass();
    phyCom->SetPhysical(phy);
    PhysicsEngine::RegisterComponent(phyCom);
    this->AddComponent(phyCom);
  
  } else if ( wallType == LEFT )
  {
  
    // Plane
    TransformComponent* trnCom =
      new TransformComponent(
        {r, 0.f, 0.f},
        {1.f, 1.f, 1.f},
        {0.f, 0.f, 1.f},
        -90.f
      );
    this->AddComponent(trnCom);

    // Graphics component
    GraphicsComponent* grpCom = new GraphicsComponent;
    Plane* pModel = new Plane(
      10, 100, // mx, mz
      1.f, 1.f, // dx, dz
      emerald  // uniform mateiral
    );
    grpCom->SetGraphical(pModel);
    RenderEngine::RegisterComponent(grpCom);
    this->AddComponent(grpCom);
    Application::RegisterGameObject(this);

    // Collision component
    CollisionComponent* colCom =
      new CollisionComponent(CCT_HALFSPACE);
    Collider* col = new HalfSpaceCollider(
      {r, 0.f, 0.f}, // point 1
      {r, 0.f, -1.f}, // point 2
      {r, 1.f, -1.f} // point 3
    );
    colCom->SetCollider(col);
    CollisionEngine::RegisterComponent(colCom);
    this->AddComponent(colCom);

    // Physics component
    PhysicsComponent* phyCom =
      new PhysicsComponent(PCT_PARTICLE);
    Particle* phy = new Particle(
      1., // mass
      {r, 0.f, 0.f}, // initial position
      {0., 0., 0.} // initial velocity
    );
    phy->SetInfMass();
    phyCom->SetPhysical(phy);
    PhysicsEngine::RegisterComponent(phyCom);
    this->AddComponent(phyCom);
  
  } else if( wallType == RIGHT )
  {

    // Plane
    TransformComponent* trnCom =
      new TransformComponent(
        {r, 0.f, 0.f},
        {1.f, 1.f, 1.f},
        {0.f, 0.f, 1.f},
        90.f
      );
    this->AddComponent(trnCom);

    // Graphics component
    GraphicsComponent* grpCom = new GraphicsComponent;
    Plane* pModel = new Plane(
      10, 100, // mx, mz
      1.f, 1.f, // dx, dz
      emerald  // uniform mateiral
    );
    grpCom->SetGraphical(pModel);
    RenderEngine::RegisterComponent(grpCom);
    this->AddComponent(grpCom);
    Application::RegisterGameObject(this);

    // Collision component
    CollisionComponent* colCom =
      new CollisionComponent(CCT_HALFSPACE);
    Collider* col = new HalfSpaceCollider(
      {r, 0.f, 0.f}, // point 1
      {r, 0.f, 1.f}, // point 2
      {r, 1.f, 1.f} // point 3
    );
    colCom->SetCollider(col);
    CollisionEngine::RegisterComponent(colCom);
    this->AddComponent(colCom);

    // Physics component
    PhysicsComponent* phyCom =
      new PhysicsComponent(PCT_PARTICLE);
    Particle* phy = new Particle(
      1., // mass
      {r, 0.f, 0.f}, // initial position
      {0., 0., 0.} // initial velocity
    );
    phy->SetInfMass();
    phyCom->SetPhysical(phy);
    PhysicsEngine::RegisterComponent(phyCom);
    this->AddComponent(phyCom);

  } else if( wallType == FRONT )
  {

    // Plane
    TransformComponent* trnCom =
      new TransformComponent(
        {0.f, 0.f, r},
        {1.f, 1.f, 1.f},
        {1.f, 0.f, 0.f},
        90.f
      );
    this->AddComponent(trnCom);

    // Graphics component
    GraphicsComponent* grpCom = new GraphicsComponent;
    Plane* pModel = new Plane(
      100, 10, // mx, mz
      1.f, 1.f, // dx, dz
      emerald  // uniform mateiral
    );
    grpCom->SetGraphical(pModel);
    RenderEngine::RegisterComponent(grpCom);
    this->AddComponent(grpCom);
    Application::RegisterGameObject(this);

    // Collision component
    CollisionComponent* colCom =
      new CollisionComponent(CCT_HALFSPACE);
    Collider* col = new HalfSpaceCollider(
      {0.f, 0.f, r}, // point 1
      {1.f, 0.f, r}, // point 2
      {1.f, 1.f, r} // point 3
    );
    colCom->SetCollider(col);
    CollisionEngine::RegisterComponent(colCom);
    this->AddComponent(colCom);

    // Physics component
    PhysicsComponent* phyCom =
      new PhysicsComponent(PCT_PARTICLE);
    Particle* phy = new Particle(
      1., // mass
      {0.f, 0.f, r}, // initial position
      {0., 0., 0.} // initial velocity
    );
    phy->SetInfMass();
    phyCom->SetPhysical(phy);
    PhysicsEngine::RegisterComponent(phyCom);
    this->AddComponent(phyCom);

  } else if( wallType == REAR )
  {

    // Plane
    TransformComponent* trnCom =
      new TransformComponent(
        {0.f, 0.f, r},
        {1.f, 1.f, 1.f},
        {1.f, 0.f, 0.f},
        -90.f
      );
    this->AddComponent(trnCom);

    // Graphics component
    GraphicsComponent* grpCom = new GraphicsComponent;
    Plane* pModel = new Plane(
      100, 10, // mx, mz
      1.f, 1.f, // dx, dz
      emerald  // uniform mateiral
    );
    grpCom->SetGraphical(pModel);
    RenderEngine::RegisterComponent(grpCom);
    this->AddComponent(grpCom);
    Application::RegisterGameObject(this);

    // Collision component
    CollisionComponent* colCom =
      new CollisionComponent(CCT_HALFSPACE);
    Collider* col = new HalfSpaceCollider(
      {0.f, 0.f, r}, // point 1
      {-1.f, 0.f, r}, // point 2
      {-1.f, 1.f, r} // point 3
    );
    colCom->SetCollider(col);
    CollisionEngine::RegisterComponent(colCom);
    this->AddComponent(colCom);

    // Physics component
    PhysicsComponent* phyCom =
      new PhysicsComponent(PCT_PARTICLE);
    Particle* phy = new Particle(
      1., // mass
      {0.f, 0.f, r}, // initial position
      {0., 0., 0.} // initial velocity
    );
    phy->SetInfMass();
    phyCom->SetPhysical(phy);
    PhysicsEngine::RegisterComponent(phyCom);
    this->AddComponent(phyCom);

  }
  

}

void
Wall::UserUpdate(float dt_)
{}
