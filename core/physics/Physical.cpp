/*
  Utworzono 28-11-2018 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Implementacja klasy Physical.
  Jest to bazowy składnik komponentu fizycznego.
*/

#include "Physical.h"

Physical::Physical(PhysicalType type_)
  : type(type_)
{}

Physical::~Physical()
{}

PhysicalType
Physical::GetType() const
{
  return type;
}

glm::quat
Physical::GetOrientation() const
{
  return glm::quat(1.f, 0.f, 0.f, 0.f);
}

glm::vec3
Physical::GetVelocity() const
{
  return glm::vec3(0.f, 0.f, 0.f);
}

float
Physical::GetMass() const
{
  return 1.f;
}
