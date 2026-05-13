#include "HalfSpaceCollider.h"
#include "SphereCollider.h"
#include "AABBCollider.h"
#include "CollisionTests.h"
#include "CollisionSolvers.h"
#include "CollisionTools.h"
#include "Collision.h"

HalfSpaceCollider::HalfSpaceCollider(
	glm::vec3 a_,
	glm::vec3 b_,
  glm::vec3 c_
)
  : Collider(COT_HALFSPACE)
{
	halfSpace = ComputeHalfSpace(a_, b_, c_);
}

HalfSpaceCollider::~HalfSpaceCollider()
{}

bool
HalfSpaceCollider::Test(Collider* collider_)
{
  bool test = false;
  if( collider_->type == COT_HALFSPACE ){
    test = TestHalfSpaceHalfSpace(
			halfSpace,
			static_cast<HalfSpaceCollider*>(collider_)->halfSpace
		);
    return test;
  }
	if( collider_->type == COT_SPHERE ){
    test = TestSphereBeforeHalfSpace(
			static_cast<SphereCollider*>(collider_)->sphere,
			halfSpace
		);
    return test;
  }
  if( collider_->type == COT_AABB ){
    test = TestAABBBeforeHalfSpace(
      static_cast<AABBCollider*>(collider_)->aabb,
      halfSpace
    );
    return test;
  }
  return test;
}

bool
HalfSpaceCollider::Solve(
  Collider* collider_,
  Collision* collision_
)
{
  bool order = true;
  if( collider_->type == COT_SPHERE ){
		Contact* contact = new Contact;
    ContactSphereHalfSpace(
			static_cast<SphereCollider*>(collider_)->sphere,
		  halfSpace,
		  *contact
	  );
    collision_->AddContact(contact);
    collision_->AddCollider(this, 0);
    collision_->AddCollider(collider_, 1);
    order = true;
    return order;
  }
  if( collider_->type == COT_AABB ){
    Contact* contact = new Contact;
    ContactAABBBeforeHalfSpace(
      static_cast<AABBCollider*>(collider_)->aabb,
      halfSpace,
      *contact
    );
    collision_->AddContact(contact);
    collision_->AddCollider(this, 0);
    collision_->AddCollider(collider_, 1);
    order = true;
    return order;
  }
  return order;
}

void
HalfSpaceCollider::SetPosition(glm::vec3& position_)
{
	halfSpace.d = glm::dot(halfSpace.n, position_);
}

glm::vec3
HalfSpaceCollider::GetPosition()
{
  return halfSpace.d * halfSpace.n;
}
