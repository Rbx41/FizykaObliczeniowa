#include "CollisionTools.h"

// Given three noncolinear points (ordered ccw), compute plane equation
HalfSpace
ComputeHalfSpace(
  glm::vec3 const &a,
	glm::vec3 const &b,
	glm::vec3 const &c)
{
  HalfSpace p;
  p.n = glm::normalize(glm::cross(b - a, c - a));
  p.d = glm::dot(p.n, a);
  return p;
}


// Computes the square distance between a point p and an AABB b
float
SqDistPointAABB(
  glm::vec3 const &p,
  AABB const &b
)
{
  float sD = 0.;
  for(int i = 0; i < 3; i++){
    float x = p[i];
    if(x < b.min[i]){
      float tmp = b.min[i] - x;
      sD += tmp * tmp;
    }
    if(x > b.max[i]){
      float tmp = x - b.max[i];
      sD += tmp * tmp;
    }
  }

  return sD;
}


/*!
  Funkcja najduje punkt q na sześcianie (AABB) a, który jest najbliżej danego
  punktu p. Dla każdej współrzędnej kartezjańskiej, współrzędna punktu p jest przycinana
  do odpowiedniego boku sześcianu jeśli leży poza sześcianem. Jeśli jej wartość jest
  z wnętrza sześcianu to jest pozostawiana niezmieniona.

  (EN) Computes and returns the closest point on AABB q to a given point p. For each
  coordinate axis the point coordinate is clamped to the box if the point
  coordinate is outside the box else is kept as is.
 */
void
ClosestPointOnAABB(
  glm::vec3 const &p, //!< dany punkt; (EN) given point
  AABB const &a, //!< sześcian; (EN) box
  glm::vec3 &q /*!< punkt na sześcianie najbliższy danemu punktowi p;
                    (EN) point on the box closest to a given point p
                */
)
{
  for( int i = 0; i < 3; i++ ){
    float v = p[i];
    if( v < a.min[i] ) v = a.min[i];
    if( v > a.max[i] ) v = a.max[i];
    q[i] = v;
  }
}