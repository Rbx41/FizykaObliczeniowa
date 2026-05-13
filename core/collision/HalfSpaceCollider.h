#ifndef HALFSPACE_COLLIDER_H
#define HALFSPACE_COLLIDER_H

#include "Collider.h"
#include "../../../thirdparty/glm/glm.hpp"
#include "CollisionStructs.h"

class HalfSpaceCollider : public Collider {
public:
  HalfSpace halfSpace;

  HalfSpaceCollider(
		glm::vec3 a_ = {0., 0., 0.},
		glm::vec3 b_ = {0., 0., 0.},
    glm::vec3 c_ = {0., 0., 0.}
	);
  virtual ~HalfSpaceCollider();
  virtual bool Test(Collider* collider_);
  virtual bool Solve(
    Collider* collider_,
    Collision* collision_
  );
  virtual void SetPosition(
    glm::vec3& position_);
  virtual glm::vec3 GetPosition();
};

#endif
