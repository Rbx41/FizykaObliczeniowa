#ifndef COLLISION_SOLVERS_H
#define COLLISION_SOLVERS_H

#include "CollisionStructs.h"

/*!
  \brief Funkcja znajdująca parametry kontaktu dla sfery zderzającej się ze
  sferą.
*/
void ContactSphereSphere(
  Sphere &s1_, //!< pierwsza sfera
  Sphere &s2_, //!< druga sfera
  Contact &c_ /*!< kontakt zawierający znalezione parametry
                 kontaktu
			        */
);

/*!
  \brief Funkcja znajdująca parametry kontaktu dla sfery zderzającej się z
  półprzestrzenią.
 */
void ContactSphereHalfSpace(
  Sphere &s_, //!< sfera
  HalfSpace  &p_, //!< półprzestrzeń
  Contact &c_ /*!< kontakt zawierający znalezione parametry
                  kontaktu
              */
);

/*!
  \brief Funkcja znajdująca parametry kontaktu dla AABB (sześcian) zderzającego się z
  półprzestrzenią.
*/
void ContactAABBBeforeHalfSpace(
  AABB      &a_, //!< AABB (sześcian)
  HalfSpace &p_, //!< półprzestrzeń
  Contact   &c_  /*!< kontakt zawierający znalezione parametry
                      kontaktu
                 */
);

/*!
  \brief Funkcja znajdująca parametry kontaktu dla AABB (sześcianu) zderzającego się ze
  sferą.
*/
void ContactAABBSphere(
  AABB    &a_, //!< AABB (sześcian)
  Sphere  &s_, //!< sfera
  Contact &c_ /*!< kontakt zawierający znalezione parametry
                  kontaktu
              */
);

/*!
  \brief Funkcja znajdująca parametry kontaktu dla AABB (sześcianu) zderzającego się z
  innym AABB.
*/
void ContactAABBAABB(
  AABB    &a1_, //!< pierwszy AABB (sześcian)
  AABB    &a2_, //!< drugi AABB
  Contact &c_   /*!< kontakt zawierający znalezione parametry
                     kontaktu
                */
);

#endif
