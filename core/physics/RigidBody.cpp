#include "RigidBody.h"
#include <assert.h>
#include <iostream>

RigidBody::RigidBody(
    float mass_,
    glm::mat3 IBody_,
    glm::vec3 position_,
    glm::quat orientation_,
    glm::vec3 velocity_,
    glm::vec3 angularVel_,
    float restitution_,
    float dFriction_,
    float sFriction_,
    float charge_,
    float damping_,
    float angDamping_
)
: Particle(
    mass_, position_, velocity_,
    restitution_, dFriction_, sFriction_,
    charge_, damping_
),
IBody(IBody_),
orientation(orientation_),
angularVel(angularVel_),
angDamping(angDamping_)
{
    type = POT_RIGID_BODY;

    rotation = glm::mat3_cast(orientation);

    assert(mass > 0.);
    massInverse = 1. / mass;

    IBodyInverse = glm::inverse(IBody);
    angularMom = rotation * IBody * glm::transpose(rotation) * angularVel;

    force = glm::vec3(0., 0., 0.);
    torque = glm::vec3(0., 0., 0.);

}

RigidBody::~RigidBody()
{}

void RigidBody::Update(float dt_)
{
}

void 
RigidBody::Convert(const glm::quat &orientation_,
        const glm::vec3 &angularMom_ ,
        glm::mat3 &rotation_,
        glm::vec3 &angularVel_)
{
    rotation_ = glm::mat3_cast(orientation_);
    angularVel_ = rotation_ * IBodyInverse * glm::transpose(rotation_) * angularMom_;
}


void
RigidBody::SetForce(const glm::vec3 &force_)
{
    force = force_;
}

void
RigidBody::AddForce(const glm::vec3 &force_)
{
    force += force_;
}

glm::vec3 RigidBody::GetForce() const
{
    return force;
}

void
RigidBody::SetTorque(const glm::vec3 &torque_)
{
    torque = torque_;
}

void
RigidBody::AddTorque(const glm::vec3 &torque_)
{
    torque += torque_;
}

glm::vec3 RigidBody::GetTorque() const
{
    return torque;
}

glm::quat
RigidBody::GetOrientation() const
{
    return orientation;
}


