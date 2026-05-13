#include "PSForces.h"
#include <iostream>


PSConstantForce::PSConstantForce(
    glm::vec3 position_, float radius_, glm::vec3 force_
) :
  position(position_), radius(radius_), force(force_)
{}

bool
PSConstantForce::TestForce(glm::vec3& objPosition)
{
    bool test = false;
    glm::vec3 relative = objPosition - position;
    float distance = glm::length(relative);
    if (distance <= radius) test = true;
    return test;
}

glm::vec3
PSConstantForce::GetForce(size_t numPar_, PSParticles* particles)
{
    return force;
}