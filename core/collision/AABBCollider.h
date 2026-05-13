#ifndef AABB_COLLIDER_H
#define AABB_COLLIDER_H

#include "Collider.h"
#include "../../../thirdparty/glm/glm.hpp"
#include "CollisionStructs.h"

class AABBCollider : public Collider {
public:
  AABB aabb;

  AABBCollider(
		glm::vec3 min_ = {-1., -1., -1.},
		glm::vec3 max_ = {1., 1., 1.}
		);
  AABBCollider(
		glm::vec3 c_ = {0., 0., 0.},
		float ex_ = 1., float ey_ = 1., float ez_ = 1.
		);
  virtual ~AABBCollider();
  virtual bool Test(Collider* collider_);
  virtual bool Solve(
    Collider* collider_,
    Collision* collision_
  );
  virtual void SetPosition(glm::vec3& position_);
  virtual glm::vec3 GetPosition();
};

#endif
