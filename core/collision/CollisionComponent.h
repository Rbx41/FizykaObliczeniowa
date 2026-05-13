/*
  Utworzono 21-11-2018 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gry na zajęcia.
  Interfejs klasy CollisionComponent.
  Jest to bazowy składnik podsystemu kolizji.
  Każdy obiekt, który ma kolidować z innymi obiektami
  musi zawierać ten składnik.
*/

#ifndef COLLISION_COMPONENT_H
#define COLLISION_COMPONENT_H

#include "../Component.h"
#include "CollisionComponentType.h"
#include "Collider.h"

class CollisionComponent : public Component
{
 public:
  CollisionComponent(
          CollisionComponentType collisionComponentType_
	  );
  virtual ~CollisionComponent();
  virtual void Update(float dt_);
  CollisionComponentType GetCollisionComponentType() const;
  void SetCollider(Collider* collider_);
  Collider* GetCollider() const;

 protected:
  CollisionComponentType collisionComponentType;
  Collider* collider;
};

#endif
