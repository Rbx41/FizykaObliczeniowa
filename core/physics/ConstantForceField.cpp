#include "ConstantForceField.h"

ConstantForceField::ConstantForceField(
			     glm::vec3 position_ , /*!< położenie źródła
						      siły */
			     glm::vec3 g_ /*!< wartość przyspieszenia
					     ziemskiego */
			     )
  : ForceField(position_),
    g(g_)
{}

ConstantForceField::~ConstantForceField()
{}

glm::vec3
ConstantForceField::GetForce(Physical& phys_)
{
  force = phys_.GetMass() * g;
  return force;
}
