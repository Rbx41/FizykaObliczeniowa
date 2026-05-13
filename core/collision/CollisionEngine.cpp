/*
  Utworzono 21-11-2018 na zajecia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gry na zajęcia.
  Implementacja klasy CollisionEngine. Silnik kolizji będący
  składnikiem silnika gry.
*/

#include "CollisionEngine.h"
#include <vector>
#include <iostream>
#include "../GameObject.h"
#include "../transform/TransformComponent.h"

namespace {
  CollisionComponents collisionComponents;
  CollisionPairs collisionPairs;
  Collisions collisions;
}

void
CollisionEngine::Update(float dt_)
{
  ClearCollisionPairs();
  ClearCollisions();
  size_t size = collisionComponents.size();

  // Update positions of colliders based on transform component
  for( size_t i = 0; i < size; ++i )
  {
    GameObject* gameObject =
      collisionComponents[i]->GetGameObject();
    TransformComponent* trnCom = nullptr;
    gameObject->GetComponent(CT_TRANSFORM, trnCom);
    if( trnCom )
    {
      Collider* collider = collisionComponents[i]->GetCollider();
      collider->SetPosition(trnCom->GetPosition());
    }
  }

  // Find all collisions
  for( size_t i = 0; i < size; ++i )
  {
    for( size_t j = i+1; j < size; ++j )
    {
      Collider* collider1 =
        collisionComponents[i]->GetCollider();
      Collider* collider2 =
        collisionComponents[j]->GetCollider();
      if( collider1->Test(collider2) )
      {
        //std::cout << "( " << i << " , " << j << " )" << std::endl;
        Collision* collision = new Collision;
        bool order = collider1->Solve(collider2, collision);
        AddCollision(collision);
        if( order )
        {
          AddCollisionPair(i, j);
        }
        else
        {
          AddCollisionPair(j, i);
        }
      }
    }
  }
}

void
CollisionEngine::RegisterComponent(CollisionComponent* component_)
{
  collisionComponents.push_back(component_);
}

void
CollisionEngine::UnregisterComponent(CollisionComponent* component_)
{
  for( size_t i = 0; i < collisionComponents.size(); ++i ){
    if( collisionComponents[i] == component_ ){
      collisionComponents[i] = collisionComponents[collisionComponents.size()-1];
      collisionComponents.pop_back();
    }
  }
}

void
CollisionEngine::GetCollisionPairs(CollisionPairs& pairs_)
{
  pairs_ = collisionPairs;
}

void
CollisionEngine::AddCollisionPair(size_t first_, size_t second_)
{
  collisionPairs.push_back(std::make_pair(first_, second_));
}

void
CollisionEngine::ClearCollisionPairs()
{
  collisionPairs.clear();
}

void
CollisionEngine::GetCollisionComponents(CollisionComponents& components_)
{
  components_ = collisionComponents;
}

void
CollisionEngine::AddCollision(
  Collision* collision_
)
{
  collisions.push_back(collision_);
}

void
CollisionEngine::ClearCollisions()
{
  for( auto collision : collisions ){
    delete collision;
  }
  collisions.clear();
}

void
CollisionEngine::GetCollisions(
  Collisions& collisions_
)
{
  collisions_ = collisions;
}
