/*
  Utworzono 21-11-2018 na zajecia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gry na zajęcia.
  Interfejs klasy CollisionEngine. Silnik kolizji będący
  składnikiem silnika gry.
*/

#ifndef COLLISION_ENGINE_H
#define COLLISION_ENGINE_H


#include "CollisionComponent.h"
#include "CollisionComponentType.h"
#include "Collision.h"
#include <vector>

using CollisionPairs = std::vector<std::pair<std::size_t,std::size_t>>;
using CollisionComponents = std::vector<CollisionComponent*>;
using Collisions = std::vector<Collision*>;

class CollisionEngine
{
public:
  static void RegisterComponent(CollisionComponent* component_);
  static void UnregisterComponent(CollisionComponent* component_);
  static void Update(float dt_);
  static void GetCollisionPairs(CollisionPairs& pairs_);
  static void AddCollisionPair(std::size_t first_, std::size_t second_);
  static void ClearCollisionPairs();
  static void GetCollisionComponents(CollisionComponents& components_);
  static void AddCollision(Collision* collision_);
  static void ClearCollisions();
  static void GetCollisions(Collisions& collisions_);
};


#endif // COLLISION_ENGINE_H
