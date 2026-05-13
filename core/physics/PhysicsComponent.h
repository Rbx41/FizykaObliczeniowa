/*
  Utworzono 14-11-2018 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gry na zajęcia.
  Interfejs klasy PhysicsComponent.
  Jest to bazowy składnik podsystemu fizycznego.
  Każdy obiekt, który ma podlegać prawom fizyki (prawdziwym lub
  sztucznym) musi zawierać ten składnik.
*/

#ifndef PHYSICS_COMPONENT_H
#define PHYSICS_COMPONENT_H

#include "../Component.h"
#include "PhysicsComponentType.h"
#include "Physical.h"

class PhysicsComponent : public Component
{
 public:
  PhysicsComponent(
          PhysicsComponentType physicsComponentType_ = PCT_NONE
	  );
  virtual ~PhysicsComponent();
  PhysicsComponentType GetPhysicsComponentType() const;
  void SetPhysical(Physical *physical_);
  Physical* GetPhysical() const;

 private:
   PhysicsComponentType physicsComponentType;
   Physical *physical;
};

#endif
