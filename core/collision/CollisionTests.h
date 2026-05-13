#ifndef COLLISION_TESTS_H
#define COLLISION_TESTS_H

#include "CollisionStructs.h"

/*
  Testing sphere against sphere
 */
// Sphere-sphere intersection test
bool
TestSphereSphere(
  Sphere const &a,
  Sphere const &b
);

/*
  Testing sphere against plane
 */
// Determine whether plane intersects sphere s
bool TestSphereHalfSpace(
  Sphere const &s, HalfSpace const &p
);

// Determine whetehr sphere is fully behind plane p
bool TestSphereBehindHalfSpace(
  Sphere const &s, HalfSpace const &p
);

// Determine whetehr sphere is fully before plane p
bool TestSphereBeforeHalfSpace(
  Sphere const &s, HalfSpace const &p
);

/*
  Testing plane against plane(s)
 */
// Determine whether plane p1 intersects plane p2
bool TestHalfSpaceHalfSpace(
  HalfSpace const &p1, HalfSpace const &p2
);

/*
  Testing AABB against AABB
*/
// Determine whether AABB intersects AABB
bool TestAABBAABB(
  AABB const &a,
  AABB const &b
);

/*
  Testing AABB against plane
*/
// Determine whether plane intersects AABB a
bool TestAABBHalfSpace(
  AABB const &a,
  HalfSpace const &p
);

// Determine whether AABB is fully behind plane p
bool TestAABBBehindHalfSpace(
  AABB const &a,
  HalfSpace const &p
);

// Determine whether AABB is fully before plane p
bool TestAABBBeforeHalfSpace(
  AABB const &a,
  HalfSpace const &p
);

/*
  Testing AABB against sphere
*/
// Determine whether AABB intersects sphere
bool TestAABBSphere(
  AABB const &a,
  Sphere const &s
);

#endif
