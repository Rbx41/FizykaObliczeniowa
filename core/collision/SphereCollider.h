#ifndef SPHERE_COLLIDER_H
#define SPHERE_COLLIDER_H

#include "Collider.h"
#include "../../../thirdparty/glm/glm.hpp"
#include "CollisionStructs.h"

class SphereCollider : public Collider {
public:
  Sphere sphere;

  SphereCollider(
		  glm::vec3 position_ = {0., 0., 0.},
		  float radius_ = 1.
		  );
  virtual ~SphereCollider();
  virtual bool Test(Collider* collider_);
  virtual bool Solve(
    Collider* collider_,
    Collision* collision_
  );
  virtual void SetPosition(glm::vec3& position_);
  virtual glm::vec3 GetPosition();
};

#endif
