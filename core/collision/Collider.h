#ifndef COLLIDER_H
#define COLLIDER_H

#include "ColliderType.h"
#include <vector>
#include "../../../thirdparty/glm/glm.hpp"

class Collision;

class Collider {
 public:
  Collider(ColliderType type_);
  virtual ~Collider();
  virtual bool Test(Collider* collider_) = 0;
  virtual bool Solve(
    Collider* collider_,
    Collision* collision_
  ) = 0;
  virtual void SetPosition(glm::vec3& position_) = 0;
  virtual glm::vec3 GetPosition() = 0;

  ColliderType type;
};

#endif
