/*
  Utworzono 03-12-2019 na zajecia "Obliczeniowa Fizyka Gier"
  przez Tomasz Karpiuk.
 */

#include "ForceField.h"

ForceField::ForceField(
	       glm::vec3 position_,
	       glm::vec3 force_,
	       bool genTorque_
	       )
  : Physical(POT_FORCE_FIELD),
    position(position_),
    force(force_),
    genTorque(genTorque_)
{}

ForceField::~ForceField()
{}

void
ForceField::Update(float dt_)
{}

glm::vec3
ForceField::GetPosition() const
{
  return position;
}

glm::vec3
ForceField::GetForce(Physical& phys_)
{
  return force;
}

bool
ForceField::GetGenTorque() const
{
  return genTorque;
}

void
ForceField::SetGenTorque(bool genTorque_)
{
  genTorque = genTorque_;
}

glm::vec3
ForceField::GetTorque(Physical& phys_) const
{
  return glm::vec3(0., 0., 0.);
}
