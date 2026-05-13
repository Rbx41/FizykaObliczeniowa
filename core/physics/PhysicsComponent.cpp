/*
  Utworzono 14-11-2018 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gry na zajęcia.
  Implementacja klasy PhysicsComponent.
  Jest to bazowy składnik podsystemu fizycznego.
  Każdy obiekt, który ma podlegać prawom fizyki (prawdziwym lub
  sztucznym) musi zawierać ten składnik.
*/

#include "PhysicsComponent.h"


PhysicsComponent::PhysicsComponent(
		 PhysicsComponentType physicsComponentType_
)
  : Component(CT_PHYSICS),
    physicsComponentType(physicsComponentType_)
{}


PhysicsComponent::~PhysicsComponent()
{}


PhysicsComponentType PhysicsComponent::GetPhysicsComponentType() const
{
  return physicsComponentType;
}

void PhysicsComponent::SetPhysical(Physical *physical_)
{
  physical = physical_;
}


Physical* PhysicsComponent::GetPhysical() const
{
  return physical;
}
