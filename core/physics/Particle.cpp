/*
  Utworzono 15-11-2018 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gry Phrank.
  Implementacja klasy Particle.
  Masa punktowa.
*/

#include "Particle.h"
#include <assert.h>
#include <iostream>
#include "../../../thirdparty/glm/gtc/matrix_transform.hpp"

Particle::Particle(
		     float mass_,
		     glm::vec3 position_,
		     glm::vec3 velocity_,
		     float restitution_,
		     float dFriction_,
		     float sFriction_,
		     float charge_,
		     float damping_
		     )
  : Physical(POT_PARTICLE),
    mass(mass_),
    position(position_),
    velocity(velocity_),
    acceleration(glm::vec3(0.f, 0.f, 0.f)),
    restitution(restitution_),
    dFriction(dFriction_),
    sFriction(sFriction_),
    charge(charge_),
    damping(damping_)
{
  assert( mass > 0. );
  massInverse = 1. / mass;
}
