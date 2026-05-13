#include "AABBCollider.h"
#include "CollisionTests.h"
#include "SphereCollider.h"
#include "HalfSpaceCollider.h"
#include "CollisionSolvers.h"
#include "Collision.h"


AABBCollider::AABBCollider(
	glm::vec3 min_,
	glm::vec3 max_
)
  : Collider(COT_AABB)
{
  aabb.min = min_;
  aabb.max = max_;
}


AABBCollider::AABBCollider(
	glm::vec3 c_,
	float ex_, float ey_, float ez_
)
  : Collider(COT_AABB)
{
  glm::vec3 e = glm::vec3(ex_, ey_, ez_);
  aabb.min = c_ - e;
  aabb.max = c_ + e;
}


AABBCollider::~AABBCollider()
{}


bool
AABBCollider::Test(Collider* collider_)
{
  bool test = false;
  if( collider_->type == COT_AABB )
	{
    test = TestAABBAABB(
			aabb,
			static_cast<AABBCollider*>(collider_)->aabb
		);
    return test;
  }
  if( collider_->type == COT_HALFSPACE )
	{
    test = TestAABBBeforeHalfSpace(
			aabb,
			static_cast<HalfSpaceCollider*>(collider_)->halfSpace
		);
    return test;
  }
  if( collider_->type == COT_SPHERE ){
    test = TestAABBSphere(
			aabb,
			static_cast<SphereCollider*>(collider_)->sphere
		);
    return test;
  }
  return test;
}


bool
AABBCollider::Solve(
  Collider* collider_,
  Collision* collision_
)
{
  bool order = true;
  if( collider_->type == COT_AABB ){
		Contact* contact = new Contact;
    ContactAABBAABB(
		  aabb,
		  static_cast<AABBCollider*>(collider_)->aabb,
		  *contact
	  );
    collision_->AddContact(contact);
    collision_->AddCollider(this, 0);
    collision_->AddCollider(collider_, 1);
    order = true;
    return order;
  }
	if( collider_->type == COT_HALFSPACE ){
		Contact* contact = new Contact;
    ContactAABBBeforeHalfSpace(
		  aabb,
		  static_cast<HalfSpaceCollider*>(collider_)->halfSpace,
		  *contact
	  );
    collision_->AddContact(contact);
    collision_->AddCollider(this, 1);
    collision_->AddCollider(collider_, 0);
    order = false;
    return order;
  }
	if( collider_->type == COT_SPHERE ){
		Contact* contact = new Contact;
    ContactAABBSphere(
		  aabb,
		  static_cast<SphereCollider*>(collider_)->sphere,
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
AABBCollider::SetPosition(glm::vec3& position_)
{
	glm::vec3 e = 0.5f * ( aabb.max - aabb.min );
  aabb.min = position_ - e;
  aabb.max = position_ + e;
}

glm::vec3
AABBCollider::GetPosition()
{
  return aabb.min + 0.5f * ( aabb.max - aabb.min );
}
