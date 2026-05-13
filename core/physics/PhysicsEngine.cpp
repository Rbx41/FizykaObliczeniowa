/*
  Utworzono 15-11-2018 na zajecia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik grier na zajęcia.
  Implementacja klasy PhysicsEngine. Silnik fizyczny będący
  składnikiem silnika gry.
*/

#include "PhysicsEngine.h"
#include <vector>
#include "../transform/TransformComponent.h"
#include "../GameObject.h"
#include "Particle.h"
#include "ForceField.h"
#include "../collision/CollisionEngine.h"
#include "ImpulseSolvers.h"
#include "PSEmitter.h"
#include "RigidBody.h"
#include "RigidBody2D.h"
#include "StaticBody2D.h"

#include <iostream>


namespace {
  using PhysicsComponents =
    std::vector<PhysicsComponent*>;
  PhysicsComponents noneComponents;
  PhysicsComponents particleComponents;
  PhysicsComponents forceFieldComponents;
  PhysicsComponents particleEmitterComponents;
  PhysicsComponents rigidBodyComponents;
  PhysicsComponents rigidBody2DComponents;
  PhysicsComponents staticBody2DComponents;

  IntegrationType integrationType = EULER;

  CollisionComponents colComs;
  CollisionPairs colPairs;
  Collisions collisions;

}

void
PhysicsEngine::Update(float dt_)
{
  // Update physics
  // Particle emitters
  UpdatePEPositions();
  for( size_t i = 0; i < particleEmitterComponents.size(); ++i ){
    particleEmitterComponents[i]->GetPhysical()->Update(dt_);
  }
  // Particles
  // Update position based on transform component
  UpdateParticlePositions();

  FromTransformToRigids();
  FromTransformToRigids2D();


  // Process collisions
  CollisionEngine::GetCollisionComponents(colComs);
  CollisionEngine::GetCollisionPairs(colPairs);
  CollisionEngine::GetCollisions(collisions);
  size_t numCols = collisions.size();

  for( size_t i = 0; i < numCols; ++i )
  {
    size_t i1 = colPairs[i].first;
    size_t i2 = colPairs[i].second;
    GameObject* obj1 = colComs[i1]->GetGameObject();
    GameObject* obj2 = colComs[i2]->GetGameObject();
    PhysicsComponent* phyCom1 = nullptr;
    obj1->GetComponent(CT_PHYSICS, phyCom1);
    PhysicsComponent* phyCom2 = nullptr;
    obj2->GetComponent(CT_PHYSICS, phyCom2);

    if( (phyCom1 != nullptr) && (phyCom2 != nullptr) )
    {
      // Particle vs froce field collision
      ParticleForceFieldCollision(phyCom1, phyCom2);   
      // Particle vs particle collision
      ParticleParticleCollision(phyCom1, phyCom2, i);

      // RigidBody vs force field collision 
      RigidForceFieldCollision(phyCom1, phyCom2);

      Rigid2DForceFieldCollision(phyCom1, phyCom2);

      RigidRigid2DCollision(phyCom1, phyCom2, i);

      RigidStatic2DCollision(phyCom1, phyCom2, i);


    }

}

 if (integrationType == EULER)
    {
      // Particles
      IntegrateParticles(dt_);
      // Rigids
      IntegrateRigids(dt_);
      IntegrateRigids2D(dt_);

    }



  FromRigidsToTransform();
  FromRigids2DToTransform();

  UpdateTransformComponents();
  // End of particles

}



void PhysicsEngine::UpdateParticlePositions()
{
  // Update position based on transform component
  for( size_t i = 0; i < particleComponents.size(); ++i )
  {
    GameObject *obj = particleComponents[i]->GetGameObject();
    if( obj )
    {
      TransformComponent *com = nullptr;
      obj->GetComponent(CT_TRANSFORM, com);
      Particle *particle =
        static_cast<Particle*>(particleComponents[i]->GetPhysical());
      if( com )
      {
        particle->SetPosition(com->position);
      }
    }
  }
}

void PhysicsEngine::UpdatePEPositions()
{
  // Update position based on transform component
  for( size_t i = 0; i < particleEmitterComponents.size(); ++i )
  {
    GameObject *obj = particleEmitterComponents[i]->GetGameObject();
    if( obj )
    {
      TransformComponent *com = nullptr;
      obj->GetComponent(CT_TRANSFORM, com);
      PSEmitter *emitter =
        static_cast<PSEmitter*>(particleEmitterComponents[i]->GetPhysical());
      if( com )
      {
        emitter->SetPosition(com->position);
      }
    }
  }
}


void PhysicsEngine::FromTransformToRigids()
{
  // Update position based on transform component
  for( size_t i = 0; i < rigidBodyComponents.size(); ++i )
  {
    GameObject *obj = rigidBodyComponents[i]->GetGameObject();
    if( obj )
    {
      TransformComponent *com = nullptr;
      obj->GetComponent(CT_TRANSFORM, com);
      RigidBody *rBody =
        static_cast<RigidBody*>(rigidBodyComponents[i]->GetPhysical());
      if( com )
      {
        rBody->SetPosition(com->position);
        rBody->orientation = com->orientation;
      }
    }
  }
}


void PhysicsEngine::FromTransformToRigids2D()
{
  // Update position based on transform component
  for( size_t i = 0; i < rigidBody2DComponents.size(); ++i )
  {
    GameObject *obj = rigidBody2DComponents[i]->GetGameObject();
    if( obj )
    {
      TransformComponent *com = nullptr;
      obj->GetComponent(CT_TRANSFORM, com);
      RigidBody2D *rBody =
        static_cast<RigidBody2D*>(rigidBody2DComponents[i]->GetPhysical());
      if( com )
      {
        rBody->SetPosition(com->position);

        glm::vec3 eulerAngles = glm::eulerAngles(com->orientation);
        rBody->orientation = eulerAngles.z;

        com->position = rBody->GetPosition();
        com->orientation = glm::angleAxis(rBody->orientation, glm::vec3(0.0f, 0.0f, 1.0f));
        com->UpdateModel();
      }
    }
  }
}






void PhysicsEngine::UpdateTransformComponents()
{
  for( size_t i = 0; i < particleComponents.size(); ++i )
  {
    GameObject *obj = particleComponents[i]->GetGameObject();
    if( obj )
    {
      TransformComponent *com = nullptr;
      obj->GetComponent(CT_TRANSFORM, com);
      Particle *particle =
        static_cast<Particle*>(particleComponents[i]->GetPhysical());
      if( com )
      {
        com->position = particle->GetPosition();
        com->UpdateModel();
      }
    }
  }
}


void PhysicsEngine::FromRigidsToTransform()
{
  for( size_t i = 0; i < rigidBodyComponents.size(); ++i )
  {
    GameObject *obj = rigidBodyComponents[i]->GetGameObject();
    if( obj )
    {
      TransformComponent *com = nullptr;
      obj->GetComponent(CT_TRANSFORM, com);
      RigidBody *rBody =
        static_cast<RigidBody*>(rigidBodyComponents[i]->GetPhysical());
      if( com )
      {
        com->position = rBody->GetPosition();
        com->orientation = rBody->orientation;
        com->UpdateModel();
      }
    }
  }
}



void PhysicsEngine::FromRigids2DToTransform()
{
  for( size_t i = 0; i < rigidBody2DComponents.size(); ++i )
  {
    GameObject *obj = rigidBody2DComponents[i]->GetGameObject();
    if( obj )
    {
      TransformComponent *com = nullptr;
      obj->GetComponent(CT_TRANSFORM, com);
      RigidBody2D *rBody =
        static_cast<RigidBody2D*>(rigidBody2DComponents[i]->GetPhysical());
      if( com )
      {
        com->position = rBody->GetPosition();
        com->orientation = glm::angleAxis(rBody->orientation, glm::vec3(0.0f, 0.0f, 1.0f));
        com->UpdateModel();
      }
    }
  }
}




void PhysicsEngine::IntegrateRigids(float dt_)
{
  // Update Rigids
  for (size_t i = 0; i < rigidBodyComponents.size(); i++)
  {
    RigidBody *rBody = 
    static_cast<RigidBody*>(rigidBodyComponents[i]->GetPhysical());
    glm::vec3 velocity = rBody->GetVelocity();
    velocity += rBody->force * rBody->GetMassInverse() * dt_;
    velocity *= pow(rBody->GetDamping(), dt_);
    rBody->SetVelocity(velocity);
    rBody->AddPosition(velocity * dt_);
    rBody->orientation += 0.5f * dt_ * glm::quat(0.f, rBody->angularVel) * rBody->orientation;
    rBody->orientation = glm::normalize(rBody->orientation);
    rBody->angularMom += rBody->torque * dt_;
    rBody->angularMom *= pow(rBody->angDamping, dt_);
    rBody->Convert(
      rBody->orientation, rBody->angularMom,
      rBody->rotation, rBody->angularVel
    );
    rBody->force = glm::vec3(0.f, 0.f, 0.f);
    rBody->torque = glm::vec3(0.f, 0.f, 0.f);


  }
  
}



void PhysicsEngine::IntegrateRigids2D(float dt_)
{
  // Update Rigids
  for (size_t i = 0; i < rigidBody2DComponents.size(); i++)
  {
    RigidBody2D *rBody = 
    static_cast<RigidBody2D*>(rigidBody2DComponents[i]->GetPhysical());
    glm::vec3 velocity = rBody->GetVelocity();
    glm::vec3 force = glm::vec3{rBody->force.x, rBody->force.y, 0.f}; 
    velocity += force * rBody->GetMassInverse() * dt_;
    velocity *= pow(rBody->GetDamping(), dt_);
    rBody->SetVelocity(velocity);
    rBody->AddPosition(velocity * dt_);
    
    //rBody->orientation += 0.5f * dt_ * glm::quat(0.f, rBody->angularVel) * rBody->orientation;
    //rBody->orientation = glm::normalize(rBody->orientation);
    rBody->orientation += 0.5f * rBody->angularVel * dt_; 
    rBody->angularMom += rBody->torque * dt_;
    rBody->angularMom *= pow(rBody->angDamping, dt_);
    rBody->Convert(
      rBody->orientation, rBody->angularMom,
      rBody->rotation, rBody->angularVel
    );
    rBody->SetForce(glm::vec2(0.f, 0.f));
    rBody->SetTorque(glm::vec2(0.f, 0.f));

  }
}




void PhysicsEngine::IntegrateParticles(float dt_)
{
  if( integrationType == EULER )
  {
    // Update particles
    for( size_t i = 0; i < particleComponents.size(); ++i )
    {
      Particle *particle =
        static_cast<Particle*>(particleComponents[i]->GetPhysical());
      glm::vec3 velocity = particle->GetVelocity();
      velocity += particle->GetAcceleration() *
        particle->GetMassInverse() * dt_;
      velocity *= powf(particle->GetDamping(), dt_);
      particle->SetVelocity(velocity);
      particle->AddPosition(velocity * dt_);
      particle->SetAcceleration(glm::vec3(0., 0., 0.));
    }
  }
}

void PhysicsEngine::ParticleForceFieldCollision(
  PhysicsComponent* phyCom1, PhysicsComponent* phyCom2
)
{
  PhysicsComponentType phyComType1 = phyCom1->GetPhysicsComponentType();
  PhysicsComponentType phyComType2 = phyCom2->GetPhysicsComponentType();
  if( (phyComType1 == PCT_PARTICLE) &&
      (phyComType2 == PCT_FORCE_FIELD) )
  {
    Particle* particle = static_cast<Particle*>(phyCom1->GetPhysical());
    ForceField* force = static_cast<ForceField*>(phyCom2->GetPhysical());
    particle->AddAcceleration(force->GetForce(*particle));
  }
  else if ( (phyComType2 == PCT_PARTICLE) &&
          (phyComType1 == PCT_FORCE_FIELD) )
  {
    Particle* particle = static_cast<Particle*>(phyCom2->GetPhysical());
    ForceField* force = static_cast<ForceField*>(phyCom1->GetPhysical());
    particle->AddAcceleration(force->GetForce(*particle));
  }
}


void PhysicsEngine::RigidForceFieldCollision(
  PhysicsComponent* phyCom1, PhysicsComponent* phyCom2
)
{
  PhysicsComponentType phyComType1 = phyCom1->GetPhysicsComponentType();
  PhysicsComponentType phyComType2 = phyCom2->GetPhysicsComponentType();
  if( (phyComType1 == PCT_RIGID_BODY ) &&
      (phyComType2 == PCT_FORCE_FIELD) )
  {
    RigidBody* rBody = static_cast<RigidBody*>(phyCom1->GetPhysical());
    ForceField* force = static_cast<ForceField*>(phyCom2->GetPhysical());
    rBody->AddForce(force->GetForce(*rBody));
    if ( force->GetGenTorque()) {
      rBody->AddTorque(force->GetForce(*rBody));
    }
  }
  else if ( (phyComType2 == PCT_PARTICLE) &&
          (phyComType1 == PCT_FORCE_FIELD) )
  {
    RigidBody* rBody = static_cast<RigidBody*>(phyCom2->GetPhysical());
    ForceField* force = static_cast<ForceField*>(phyCom1->GetPhysical());
    rBody->AddForce(force->GetForce(*rBody));
    if (force->GetGenTorque()) {
      // Policz moment siły i dodaj do ciała sztywnego
      rBody->AddTorque(force->GetTorque(*rBody));
    }
  }
}



void PhysicsEngine::Rigid2DForceFieldCollision(
  PhysicsComponent* phyCom1, PhysicsComponent* phyCom2
)
{
  PhysicsComponentType phyComType1 = phyCom1->GetPhysicsComponentType();
  PhysicsComponentType phyComType2 = phyCom2->GetPhysicsComponentType();
  if( (phyComType1 == PCT_RIGID_BODY2D ) &&
      (phyComType2 == PCT_FORCE_FIELD) )
  {
    RigidBody2D* rBody = static_cast<RigidBody2D*>(phyCom1->GetPhysical());
    ForceField* force = static_cast<ForceField*>(phyCom2->GetPhysical());
    rBody->AddForce(force->GetForce(*rBody));
    if ( force->GetGenTorque()) {
      rBody->AddTorque(force->GetForce(*rBody));
    }
  }
  else if ( (phyComType2 == PCT_RIGID_BODY2D) &&
          (phyComType1 == PCT_FORCE_FIELD) )
  {
    RigidBody2D* rBody = static_cast<RigidBody2D*>(phyCom2->GetPhysical());
    ForceField* force = static_cast<ForceField*>(phyCom1->GetPhysical());
    rBody->AddForce(force->GetForce(*rBody));
    if (force->GetGenTorque()) {
      // Policz moment siły i dodaj do ciała sztywnego
      rBody->AddTorque(force->GetTorque(*rBody));
    }
  }
}





void PhysicsEngine::ParticleParticleCollision(
  PhysicsComponent* phyCom1, PhysicsComponent* phyCom2,
  int i
)
{
  PhysicsComponentType phyComType1 = phyCom1->GetPhysicsComponentType();
  PhysicsComponentType phyComType2 = phyCom2->GetPhysicsComponentType();    
  if( (phyComType1 == PCT_PARTICLE) &&
      (phyComType2 == PCT_PARTICLE) )
  {
    Particle* particle1 = static_cast<Particle*>(phyCom1->GetPhysical());
    Particle* particle2 = static_cast<Particle*>(phyCom2->GetPhysical());
    // Solve impulse collisions
    //std::cout << "solving massive point vs massive point" << std::endl;
    glm::vec3 r1 = particle1->GetPosition();
    glm::vec3 r2 = particle2->GetPosition();
    glm::vec3 v1 = particle1->GetVelocity();
    glm::vec3 v2 = particle2->GetVelocity();

    size_t cn = collisions[i]->GetContactNumber();
    //std::cout << "cn = " << cn << std::endl;
    if( cn >= 1 )
    {
      Contact* contact = collisions[i]->GetContact(0);

      VImpulsePointPoint(
        contact->normal,
        v1,
        particle1->GetMassInverse(),
        particle1->GetRestitution(),
        v2,
        particle2->GetMassInverse(),
        particle2->GetRestitution()
      );

      PImpulsePointPoint(
        contact->normal,
        contact->depth,
        r1,
        particle1->GetMassInverse(),
        r2,
        particle2->GetMassInverse()
      );

    }

    particle1->SetPosition(r1);
    particle2->SetPosition(r2);
    particle1->SetVelocity(v1);
    particle2->SetVelocity(v2);

  }
}

void
PhysicsEngine::RegisterComponent(
  PhysicsComponent* component_
)
{
  component_->GetPhysicsComponentType();

  switch(component_->GetPhysicsComponentType()){
  case PCT_NONE:
    noneComponents.push_back(component_);
    return;
  case PCT_PARTICLE:
    particleComponents.push_back(component_);
    return;
  case PCT_FORCE_FIELD:
    forceFieldComponents.push_back(component_);
    return;
  case PCT_PARTICLE_EMITTER:
    particleEmitterComponents.push_back(component_);
    return;
  case PCT_RIGID_BODY:
    rigidBodyComponents.push_back(component_);
    return;
  case PCT_RIGID_BODY2D:
    rigidBody2DComponents.push_back(component_);
    return;
  case PCT_STATIC_BODY2D:
    staticBody2DComponents.push_back(component_);
    return;

  };
}

void
PhysicsEngine::UnregisterComponent(
  PhysicsComponent* component_)
{
  switch(component_->GetPhysicsComponentType()){
  case PCT_NONE:
    for( std::size_t i = 0; i < noneComponents.size(); ++i ){
      if( noneComponents[i] == component_ ){
        noneComponents[i] =
          noneComponents[noneComponents.size()-1];
        noneComponents.pop_back();
      }
    }
    return;
  case PCT_PARTICLE:
    for( size_t i = 0; i < particleComponents.size(); ++i ){
      if( particleComponents[i] == component_ ){
        particleComponents[i] =
          particleComponents[particleComponents.size()-1];
        particleComponents.pop_back();
      }
    }
    return;
  case PCT_FORCE_FIELD:
    for( size_t i = 0; i < forceFieldComponents.size(); ++i ){
      if( forceFieldComponents[i] == component_ ){
        forceFieldComponents[i] =
          forceFieldComponents[forceFieldComponents.size()-1];
        forceFieldComponents.pop_back();
      }
    }
    return;
  case PCT_PARTICLE_EMITTER:
    for( size_t i = 0; i < particleEmitterComponents.size(); ++i ){
      if( particleEmitterComponents[i] == component_ ){
        particleEmitterComponents[i] =
          particleEmitterComponents[particleEmitterComponents.size()-1];
        particleEmitterComponents.pop_back();
      }
    }
  case PCT_RIGID_BODY:
    for( size_t i = 0; i < rigidBodyComponents.size(); ++i ){
      if( rigidBodyComponents[i] == component_ ){
        rigidBodyComponents[i] =
          rigidBodyComponents[rigidBodyComponents.size()-1];
        rigidBodyComponents.pop_back();
      }
    }

  case PCT_RIGID_BODY2D:
  for( size_t i = 0; i < rigidBody2DComponents.size(); ++i ){
    if( rigidBody2DComponents[i] == component_ ){
      rigidBody2DComponents[i] =
        rigidBody2DComponents[rigidBody2DComponents.size()-1];
      rigidBody2DComponents.pop_back();
    }
  }

  case PCT_STATIC_BODY2D:
  for( size_t i = 0; i < staticBody2DComponents.size(); ++i ){
    if( staticBody2DComponents[i] == component_ ){
      staticBody2DComponents[i] =
        staticBody2DComponents[staticBody2DComponents.size()-1];
      staticBody2DComponents.pop_back();
    }
  }


    

  }

}

void
PhysicsEngine::SetIntegrationType(IntegrationType type_)
{
  integrationType = type_;
}

IntegrationType
PhysicsEngine::GetIntegrationType()
{
  return integrationType;
}





// void PhysicsEngine::RigidRigidCollision(
//   PhysicsComponent* phyCom1, PhysicsComponent* phyCom2,
//   int i
// )
// {
//   PhysicsComponentType phyComType1 = phyCom1->GetPhysicsComponentType();
//   PhysicsComponentType phyComType2 = phyCom2->GetPhysicsComponentType();    
//   if( (phyComType1 == PCT_RIGID_BODY) &&
//       (phyComType2 == PCT_RIGID_BODY) )
//   {
//     RigidBody* rBody1 = static_cast<RigidBody*>(phyCom1->GetPhysical());
//     RigidBody* rBody2 = static_cast<RigidBody*>(phyCom2->GetPhysical());
//     // Solve impulse collisions
//     //std::cout << "solving massive point vs massive point" << std::endl;
//     glm::vec3 r1 = rBody1->GetPosition();
//     glm::vec3 r2 = rBody2->GetPosition();
//     glm::vec3 v1 = rBody1->GetVelocity();
//     glm::vec3 v2 = rBody2->GetVelocity();
//     glm::vec3 o1 = rBody1->angularVel;
//     glm::vec3 o2 = rBody2->angularVel;


//     size_t cn = collisions[i]->GetContactNumber();
//     //std::cout << "cn = " << cn << std::endl;
//     if( cn >= 1 )
//     {
    
//       Contact* contact = collisions[i]->GetContact(0);


//       VImpulseRigidRigid(
//          contact->normal,
//          contact->depth,
//          r1,
//          rBody1->GetMassInverse(),
//          rBody1->GetMass(),
//          r2,
//          rBody2->GetMassInverse(),
//          rBody2->GetMass()
//       );
//         // glm::vec3 &n_,
//         // float d_,
//         // glm::vec3 &r1_,
//         // float im1_,
//         // float m1_,
//         // glm::vec3 &r2_,
//         // float im2_,
//         // float m2_



//       // VImpulseRigidRigid(
//       //   glm::vec3 &p_, 
//       //   glm::vec3 &n_, 
//       //   glm::vec3 &p1_,  glm::vec3 &v1_,
//       //     float im1_,
//       //   glm::vec3 &o1_,
//       //   glm::vec3 &ibi1_,
//       //   float rs1_,
//       //   float df1_,
//       //   glm::vec3 &p2_,
//       //   glm::vec3 &v2_,
//       //     float im2_,
//       //   glm::vec3 &o2_,
//       //   glm::vec3 &ibi2_,
//       //     float rs2_,
//       //   float df2_
//       // );

//       // VImpulsePointPoint(
//       //   contact->normal,
//       //   v1,
//       //   rBody1->GetMassInverse(),
//       //   rBody1->GetRestitution(),
//       //   v2,
//       //   rBody2->GetMassInverse(),
//       //   rBody2->GetRestitution()
//       // );

//       PImpulsePointPoint(
//         contact->normal,
//         contact->depth,
//         r1,
//         rBody1->GetMassInverse(),
//         r2,
//         rBody2->GetMassInverse()
//       );

//     }

//     rBody1->SetPosition(r1);
//     rBody2->SetPosition(r2);
//     rBody1->SetVelocity(v1);
//     rBody2->SetVelocity(v2);


//   }
// }







void PhysicsEngine::RigidRigid2DCollision(
  PhysicsComponent* phyCom1, PhysicsComponent* phyCom2,
  int i
)
{
  PhysicsComponentType phyComType1 = phyCom1->GetPhysicsComponentType();
  PhysicsComponentType phyComType2 = phyCom2->GetPhysicsComponentType();    
  if( (phyComType1 == PCT_RIGID_BODY2D) &&
      (phyComType2 == PCT_RIGID_BODY2D) )
  {
    RigidBody2D* rBody1 = static_cast<RigidBody2D*>(phyCom1->GetPhysical());
    RigidBody2D* rBody2 = static_cast<RigidBody2D*>(phyCom2->GetPhysical());
    // Solve impulse collisions
    //std::cout << "solving massive point vs massive point" << std::endl;
    glm::vec3 r1 = rBody1->GetPosition();
    glm::vec3 r2 = rBody2->GetPosition();
    glm::vec3 v1 = rBody1->GetVelocity();
    glm::vec3 v2 = rBody2->GetVelocity();
    //float o1 = rBody1->angularVel;
    //float o2 = rBody2->angularVel;


    size_t cn = collisions[i]->GetContactNumber();
    //std::cout << "cn = " << cn << std::endl;
    if( cn >= 1 )
    {
    
      Contact* contact = collisions[i]->GetContact(0);


      VImpulseRigidRigid(
         contact->normal,
         contact->depth,
         r1,
         v1,
         rBody1->GetMassInverse(),
         rBody1->GetMass(),
         rBody1->velDamping,
         r2,
         v2,
         rBody2->GetMassInverse(),
         rBody2->GetMass(),
         rBody2->velDamping
      );
    


    }

    rBody1->SetPosition(r1);
    rBody2->SetPosition(r2);
    rBody1->SetVelocity(v1);
    rBody2->SetVelocity(v2);


  }
}









void PhysicsEngine::RigidStatic2DCollision(
  PhysicsComponent* phyCom1, PhysicsComponent* phyCom2,
  int i
)
{
  PhysicsComponentType phyComType1 = phyCom1->GetPhysicsComponentType();
  PhysicsComponentType phyComType2 = phyCom2->GetPhysicsComponentType();    
  if( ((phyComType1 == PCT_RIGID_BODY2D) &&
      (phyComType2 == PCT_STATIC_BODY2D)) )
  {
    //std::cout<<"RigidStatic2DCollision_1 \n";
    RigidBody2D* rBody1 = static_cast<RigidBody2D*>(phyCom1->GetPhysical());
    StaticBody2D* rBody2 = static_cast<StaticBody2D*>(phyCom2->GetPhysical());
    // Solve impulse collisions
    //std::cout << "solving massive point vs massive point" << std::endl;
    glm::vec3 r1 = rBody1->GetPosition();
    glm::vec3 r2 = rBody2->GetPosition();
    glm::vec3 v1 = rBody1->GetVelocity();
    glm::vec3 v2 = glm::vec3{0.f,0.f,0.f};
    //float o1 = rBody1->angularVel;
    //float o2 = rBody2->angularVel;


    size_t cn = collisions[i]->GetContactNumber();
    //std::cout << "cn = " << cn << std::endl;
    if( cn >= 1 )
    {
      Contact* contact = collisions[i]->GetContact(0);
      VImpulseRigidRigid(
         contact->normal,
         contact->depth,
         r1,
         v1,
         rBody1->GetMassInverse(),
         rBody1->GetMass(),
         rBody1->velDamping,
         r2,
         v2,
         rBody2->GetMassInverse(),
         rBody2->GetMass(),
         rBody2->velDamping
      );
    }
    rBody1->SetPosition(r1);
    rBody2->SetPosition(r2);
    rBody1->SetVelocity(v1);

  }
   if( ((phyComType1 == PCT_STATIC_BODY2D) &&
      (phyComType2 == PCT_RIGID_BODY2D)) )
  {
    StaticBody2D* rBody1 = static_cast<StaticBody2D*>(phyCom1->GetPhysical());
    RigidBody2D* rBody2 = static_cast<RigidBody2D*>(phyCom2->GetPhysical());
    // Solve impulse collisions
    //std::cout << "solving massive point vs massive point" << std::endl;
    glm::vec3 r1 = rBody1->GetPosition();
    glm::vec3 r2 = rBody2->GetPosition();
    glm::vec3 v1 = glm::vec3{0.f,0.f,0.f};
    glm::vec3 v2 = rBody2->GetVelocity();
    //float o1 = rBody1->angularVel;
    //float o2 = rBody2->angularVel;


    size_t cn = collisions[i]->GetContactNumber();
    //std::cout << "cn = " << cn << std::endl;
    if( cn >= 1 )
    {
      // std::cout<<"RigidStatic2DCollision_2 \n";
      Contact* contact = collisions[i]->GetContact(0);
      VImpulseRigidRigid(
         contact->normal,
         contact->depth,
         r1,
         v1,
         rBody1->GetMassInverse(),
         rBody1->GetMass(),
         rBody1->velDamping,
         r2,
         v2,
         rBody2->GetMassInverse(),
         rBody2->GetMass(),
         rBody2->velDamping
      );
    }
    rBody1->SetPosition(r1);
    rBody2->SetPosition(r2);
    rBody2->SetVelocity(v2);

  }
}