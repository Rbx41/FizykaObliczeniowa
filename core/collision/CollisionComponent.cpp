/*
  Utworzono 21-11-2018 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gry na zajęcia.
  Implementacja klasy CollisionComponent.
  Jest to bazowy składnik podsystemu kolizji.
  Każdy obiekt, który ma kolidować z innymi obiektami
  musi zawierać ten składnik.
*/

#include "CollisionComponent.h"
#include <iostream>

CollisionComponent::CollisionComponent(
		 CollisionComponentType collisionComponentType_
		 )
  : Component(CT_COLLISION),
    collisionComponentType(collisionComponentType_)
{}

CollisionComponent::~CollisionComponent()
{}

void
CollisionComponent::Update(float dt_)
{}

CollisionComponentType
CollisionComponent::GetCollisionComponentType() const
{
  return collisionComponentType;
}

void
CollisionComponent::SetCollider(Collider* collider_)
{
  collider = collider_;
}

Collider*
CollisionComponent::GetCollider() const
{
  return collider;
}
