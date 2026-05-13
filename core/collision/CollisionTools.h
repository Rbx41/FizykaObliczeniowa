#ifndef COLLISION_TOOLS_H
#define COLLISION_TOOLS_H

#include "CollisionStructs.h"

/*!
  \brief Znajduje płaszczyznę na podstawie trzech punktów ułożonych przeciwnie
  do ruchu wskazówek zegara (prawoskrętnie).
 */
// Given three noncolinear points (ordered ccw), compute plane equation
HalfSpace
ComputeHalfSpace(
	glm::vec3 const &a, //!< współrzędne punktu 1
	glm::vec3 const &b, //!< współrzędne punktu 2
	glm::vec3 const &c  //!< współrzędne punktu 3
);

/*!
  \brief Znajduje kwadrat odległości punktu p od sześcianu (AABB).
*/
// Computes the square distance between a point p and an AABB b
float
SqDistPointAABB(
  glm::vec3 const &p, //!< współrzędne punktu
  AABB const &b        //!< sześcian
);

/*!
  \brief Znajduje punkt q na sześcianie (AABB) a, który jest najbliżej danego
  punktu p.
 */
// Computes and returns the closest point on AABB q to a given point p
void
ClosestPointOnAABB(
  glm::vec3 const &p, //!< dany punkt
  AABB const &a, //!< sześcian
  glm::vec3 &q //!< punkt na sześcianie najbliższy danemu punktowi p
);

#endif
