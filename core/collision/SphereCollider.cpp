#include "SphereCollider.h"
#include "CollisionTests.h"
#include "CollisionSolvers.h"
#include "Collision.h"
#include "HalfSpaceCollider.h"
#include "AABBCollider.h"

SphereCollider::SphereCollider(
				 glm::vec3 position_,
				 float radius_
				 )
  : Collider(COT_SPHERE)
{
  sphere.c = position_;
  sphere.r = radius_;
}

SphereCollider::~SphereCollider()
{}

bool
SphereCollider::Test(Collider* collider_)
{
  bool test = false;
  if( collider_->type == COT_SPHERE ){
    test = TestSphereSphere(
				 sphere,
				 static_cast<SphereCollider*>(collider_)->sphere
				 );
    return test;
  }
  if( collider_->type == COT_HALFSPACE ){
    test = TestSphereHalfSpace(
      sphere,
      static_cast<HalfSpaceCollider*>(collider_)->halfSpace
    );
    return test;
  }
  if( collider_->type == COT_AABB ){
    test = TestAABBSphere(
      static_cast<AABBCollider*>(collider_)->aabb,
      sphere
    );
    return test;
  }
  return test;
}

bool
SphereCollider::Solve(
  Collider* collider_,
  Collision* collision_
)
{
  bool order = true;
  if( collider_->type == COT_SPHERE ){
		Contact* contact = new Contact;
    ContactSphereSphere(
		  sphere,
		  static_cast<SphereCollider*>(collider_)->sphere,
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
    ContactSphereHalfSpace(
      sphere,
      static_cast<HalfSpaceCollider*>(collider_)->halfSpace,
      *contact
    );
    collision_->AddContact(contact);
    collision_->AddCollider(this, 1);
    collision_->AddCollider(collider_, 0);
    order = false;
    return order;
  }
  if( collider_->type == COT_AABB ){
    Contact* contact = new Contact;
    ContactAABBSphere(
      static_cast<AABBCollider*>(collider_)->aabb,
      sphere,
      *contact
    );
    collision_->AddContact(contact);
    collision_->AddCollider(this, 1);
    collision_->AddCollider(collider_, 0);
    order = false;
    return order;
  }
  return order;
}

void
SphereCollider::SetPosition(glm::vec3& position_)
{
  sphere.c = position_;
}

glm::vec3
SphereCollider::GetPosition()
{
  return sphere.c;
}
