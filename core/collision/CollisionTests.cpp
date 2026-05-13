#include "CollisionTests.h"
#include "CollisionTools.h"

/*
  Testing sphere against sphere
 */
// Sphere-sphere intersection test
bool
TestSphereSphere(
  Sphere const &a,
  Sphere const &b
)
{
  // Calculate squared distance between centers
  glm::vec3 d = a.c - b.c;
  float d2 = glm::dot(d, d);
  // Calculate sum of radii
  float rSum = a.r + b.r;
  // Spheres intersect if squared distance is
  // less than squared sum of radii
  return d2 <= rSum * rSum;
}

/*
  Testing sphere against HalfSpace
 */
// Determine whether plane intersects sphere s
bool
TestSphereHalfSpace(
  Sphere const &s, HalfSpace const &p)
{
  // For a normalized plane, evaluating the HalfSpace equation
  // for a point gives the signed distance of the point to the plane
  float d = glm::dot(p.n, s.c) - p.d;
  // If sphere center within +/-radius from plane, plane intersects sphere
  return fabs(d) <= s.r;
}

// Determine whetehr sphere is fully behind plane p
bool
TestSphereBehindHalfSpace(
  Sphere const &s, HalfSpace const &p)
{
  float d = glm::dot(p.n, s.c) - p.d;
  // If sphere center below -radius from plane, sphere inside
  // negative halfspace of plane
  return d < -s.r;
}

// Determine whetehr sphere is fully before plane p
bool
TestSphereBeforeHalfSpace(
  Sphere const &s, HalfSpace const &p)
{
  float d = glm::dot(p.n, s.c) - p.d;
  // If sphere center below (or equals) radius from plane,
  // sphere intersects negative halfspace of plane
  return d <= s.r;
}

/*
  Testing plane against plane(s)
 */
// Determine whether plane p1 intersects plane p2
bool TestHalfSpaceHalfSpace(
  HalfSpace const &p1, HalfSpace const &p2)
{
  // Compute direction of intersection line
  glm::vec3 d = glm::cross(p1.n, p2.n);
  // If d is zero, planes are parallel and therfore they are
  // not intersecting
  if( glm::dot(d, d) < 1.e-7 ) return false;
  return true;
}

/*
  Testing AABB against AABB
*/
// Determine whether AABB intersects AABB
bool TestAABBAABB(
  AABB const &a,
  AABB const &b
)
{
  // Exit with no intersection if separated along an axis
  if(a.max.x < b.min.x || a.min.x > b.max.x) return false;
  if(a.max.y < b.min.y || a.min.y > b.max.y) return false;
  if(a.max.z < b.min.z || a.min.z > b.max.z) return false;
  // If we are here there is overlaping on all axes, AABBs are intersecting
  return true;
}

/*
  Testing AABB against plane
*/
// Determine whether plane intersects AABB a
bool TestAABBHalfSpace(
  AABB const &a,
  HalfSpace const &p
)
{
  // Compute AABB center
  glm::vec3 c = (a.min + a.max) * 0.5f;
  // Compute positive extents
  glm::vec3 e = a.max - c;
  // Compute the projection interval radius of box a
  // onto L(t) = a.c + t * p.n
  float r = e.x * fabs(p.n.x) + e.y * fabs(p.n.y) + e.z * fabs(p.n.z);
  // Compute distance of box center from plane
  float s = glm::dot(p.n, c) - p.d;
  // Intersection happens when s falls within [-r,r]
  return fabs(s) <= r;
}

// Determine whether AABB is fully behind plane p
bool TestAABBBehindHalfSpace(
  AABB const &a,
  HalfSpace const &p
)
{
  glm::vec3 c = (a.min + a.max) * 0.5f;
  glm::vec3 e = a.max - c;
  float r = e.x * fabs(p.n.x) + e.y * fabs(p.n.y) + e.z * fabs(p.n.z);
  float s = glm::dot(p.n, c) - p.d;
  // Intersection happens when s is less-equal than -r
  return s <= -r;
}

// Determine whether AABB is fully before plane p
bool TestAABBBeforeHalfSpace(
  AABB const &a,
  HalfSpace const &p
)
{
  glm::vec3 c = (a.min + a.max) * 0.5f;
  glm::vec3 e = a.max - c;
  float r = e.x * fabs(p.n.x) + e.y * fabs(p.n.y) + e.z * fabs(p.n.z);
  float s = glm::dot(p.n, c) - p.d;
  // Intersection happens when s is less-equal than r
  return s <= r;
}

/*
  Testing AABB against sphere
 */
// Determine whether AABB intersects sphere
bool TestAABBSphere(
  AABB const &a,
  Sphere const &s
)
{
  // Compute squared distance between sphere center and AABB
  float sD = SqDistPointAABB(s.c, a);
  // Intersection happens when distance (or squared distance)
  // is less or equal than radiur (or squared radius)
  return sD <= s.r * s.r;
}