#include "CollisionSolvers.h"
#include "CollisionTools.h"

/*!
  Funkcja znajduje parametry kontaktu dla sfery zderzającej się ze sferą.
  Znalezione parametry kontaktu zą zwracane poprzez referencję c. Funkcja zwraca
  kierunek zderzenia zwrócony od środka pierwszej sfery do środka drugiej sfery.
  Punkt kontaktu to punkt na drugiej sferze na linii łączącej środki sfer.
*/
void ContactSphereSphere(
	Sphere &s1_, //!< pierwsza sfera
  Sphere &s2_, //!< druga sfera
	Contact &c_ /*!< kontakt zawierający znalezione parametry
					      kontaktu
				       */
)
{
  glm::vec3 r1 = s1_.c;
  glm::vec3 r = s2_.c - r1;
  glm::vec3 n = glm::normalize(r);
  float d = glm::length(r);
  float R2 = s2_.r;
  c_.position = r1 + (d - R2) * n;
  c_.normal = n;
  c_.depth = s1_.r + R2 - d;
}

/*!
  Funkcja znajduje parametry kontaktu dla sfery zderzającej się z półprzestrzenią.
  Znalezione parametry kontaktu zą zwracane poprzez referencję c. Funkcja zwraca
  kierunek zderzenia zwrócony od półprzestrzeni do środka sfery. Punkt kontaktu
  to punkt na płaszczyźnie najbliższy środkowi sfery.
 */
void ContactSphereHalfSpace(
  Sphere &s_, //!< sfera
  HalfSpace &p_, //!< półprzestrzeń
  Contact &c_ /*!< kontakt zawierający znalezione parametry
                  kontaktu
              */
)
{
  glm::vec3 n = p_.n;
  glm::vec3 r = s_.c;
  float R = s_.r;
  float d = glm::dot(n, r) - p_.d;
  c_.position = r - d * n;
  c_.normal = n;
  c_.depth = R - d;
}

/*!
  Funkcja znajduje parametry kontaktu dla AABB (sześcianu) zderzającego się z
  półprzestrzenią.
  Znalezione parametry kontaktu zą zwracane poprzez referencję c. Funkcja zwraca
  kierunek zderzenia zwrócony od półprzestrzeni do środka sześcianu. Punkt kontaktu
  to punkt na płaszczyźnie najbliższy środkowi sześcianu.
*/
void ContactAABBBeforeHalfSpace(
  AABB      &a_, //!< AABB (sześcian)
  HalfSpace &p_, //!< półprzestrzeń
  Contact   &c_ /*!< kontakt zawierający znalezione parametry
                     kontaktu
                */
)
{
  glm::vec3 r = (a_.min + a_.max) * 0.5f;
  glm::vec3 e = a_.max - r;
  glm::vec3 n = p_.n;
  float R = e.x * fabs(n.x) +
    e.y * fabs(n.y) + e.z * fabs(n.z);
  float d = glm::dot(n, r) - p_.d;
  c_.position = r - d * n;
  c_.normal = n;
  c_.depth = R - d;
}

/*!
  Funkcja znajduje parametry kontaktu dla AABB (sześcianu) zderzającego się ze sferą.
  Znalezione parametry kontaktu zą zwracane poprzez referencję c. Funkcja zwraca
  kierunek zderzenia zwrócony od pozycji kontaktu położonego na sześcianie
  do środka sfery. Punkt kontaktu to punkt na sześcianie położony najbliżej środka
  sfery.
*/
void ContactAABBSphere(
  AABB   &a_, //!< AABB (sześcian)
  Sphere &s_, //!< sfera
  Contact &c_ /*!< kontakt zawierający znalezione parametry
                   kontaktu
              */
)
{
  glm::vec3 p = s_.c;
  glm::vec3 q;
  ClosestPointOnAABB(p, a_, q);
  glm::vec3 r = p - q;
  glm::vec3 n = glm::normalize(r);
  float d = glm::length(r);
  c_.position = q;
  c_.normal = n;
  c_.depth = s_.r - d;
}

/*!
  \brief Funkcja znajdująca parametry kontaktu dla AABB (sześcianu) zderzającego się z
  innym AABB.
*/
void ContactAABBAABB(
  AABB    &a1_, //!< pierwszy AABB (sześcian)
  AABB    &a2_, //!< drugi AABB
  Contact &c_ /*!< kontakt zawierający znalezione parametry
                   kontaktu
               */
)
{
  glm::vec3 r1 = (a1_.min + a1_.max) * 0.5f;
  glm::vec3 r2 = (a2_.min + a2_.max) * 0.5f;
  glm::vec3 r = r2 - r1;
  glm::vec3 e1 = a1_.max - r1;
  glm::vec3 e2 = a2_.max - r2;
  glm::vec3 e = e1 + e2;
  glm::vec3 d = e - glm::abs(r);

  int i_min = 0;
  float depth = d[i_min];
  for( int i = 1; i < 3; i++ )
    if( d[i] < depth ){
      i_min = i;
      depth = d[i_min];
    }

  c_.position = r1;
  c_.depth = depth;

  if( i_min == 0 ){
    if( r1[i_min] < r2[i_min] )
      c_.normal = glm::vec3(1.f, 0.f, 0.f);
    else
      c_.normal = glm::vec3(-1.f, 0.f, 0.f);
    return;
  }

  if( i_min == 1 ){
    if( r1[i_min] < r2[i_min] )
      c_.normal = glm::vec3(0.f, 1.f, 0.f);
    else
      c_.normal = glm::vec3(0.f, -1.f, 0.f);
    return;
  }

  if( i_min == 2 ){
    if( r1[i_min] < r2[i_min] )
      c_.normal = glm::vec3(0.f, 0.f, 1.f);
    else
      c_.normal = glm::vec3(0.f, 0.f, -1.f);
    return;
  }

}
