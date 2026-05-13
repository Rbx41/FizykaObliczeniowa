/*
  Utworzono 14-11-2018 na zajecia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Interfejs klasy PhysicsEngine. Silnik fizyczny będący
  składnikiem silnika gry.
*/

#ifndef PHYSICS_ENGINE_H
#define PHYSICS_ENGINE_H

#include "PhysicsComponent.h"
#include "PhysicsComponentType.h"

enum IntegrationType { EULER };

class PhysicsEngine {
public:

  static void RegisterComponent(
    PhysicsComponent* component_
  );
  static void UnregisterComponent(
    PhysicsComponent* component_
  );
  static void Update(float dt_);
  static void SetIntegrationType(IntegrationType type_);
  static IntegrationType GetIntegrationType();
private:
  static void UpdateParticlePositions();
  static void UpdatePEPositions();
  static void FromTransformToRigids();
  static void FromTransformToRigids2D();

  
  static void UpdateTransformComponents();
  static void FromRigidsToTransform();
  static void FromRigids2DToTransform();
  static void IntegrateParticles(float dt_);
  static void IntegrateRigids(float dt_);
  static void IntegrateRigids2D(float dt_);

  static void ParticleForceFieldCollision(
    PhysicsComponent* phyCom1, PhysicsComponent* phyCom2 
  );
  static void RigidForceFieldCollision(
    PhysicsComponent* phyCom1, PhysicsComponent* phyCom2 
  );
  static void Rigid2DForceFieldCollision(
    PhysicsComponent* phyCom1, PhysicsComponent* phyCom2 
  );
  static void ParticleParticleCollision(
    PhysicsComponent* phyCom1, PhysicsComponent* phyCom2,
    int i
  );

  // static void RigidRigidCollision(
  //   PhysicsComponent* phyCom1, PhysicsComponent* phyCom2,
  //   int i 
  // );
  static void RigidStatic2DCollision(
    PhysicsComponent* phyCom1, PhysicsComponent* phyCom2,
    int i 
  );
  
   static void RigidRigid2DCollision(
    PhysicsComponent* phyCom1, PhysicsComponent* phyCom2,
    int i 
  );

};

#endif
