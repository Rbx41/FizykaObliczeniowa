#include "RigidBody2D.h"
#include <assert.h>
#include <iostream>

RigidBody2D::RigidBody2D(
    float mass_,
    float IBody_,
    glm::vec2 position_,
    float orientation_,
    glm::vec2 velocity_,
    float angularVel_,
    float restitution_,
    float dFriction_,
    float sFriction_,
    float charge_,
    float damping_,
    float angDamping_,
    float velDamping_

   
)
: Particle(
    mass_, glm::vec3(position_.x,position.y,0.f), glm::vec3(velocity_.x, velocity_.y, 0.f),
    restitution_, dFriction_, sFriction_,
    charge_, damping_
),
IBody(IBody_),
orientation(orientation_),
angularVel(angularVel_),
angDamping(angDamping_),
velDamping(velDamping_)

{
    type = POT_RIGID_BODY;

    rotation = orientation;

    assert(mass > 0.);
    // if (mass_ > 10000){
    //     massInverse = 0;
    // }
    // else {
    //     massInverse = 1. / mass;
    // } 
    massInverse = 1. / mass;

    // if (IBody){
    //     IBodyInverse = 0;
    // }    
    // else{
    //     IBodyInverse = 1.f/IBody;
    // }
    IBodyInverse = 1.f/IBody;

    angularMom.z = IBody * angularVel ;

    force = glm::vec3(0., 0. ,0.);
    torque = glm::vec3(0., 0. ,0.);

    

}

RigidBody2D::~RigidBody2D()
{}

void RigidBody2D::Update(float dt_)
{
}

void 
RigidBody2D::Convert(const float &orientation_,
        const glm::vec3 &angularMom_,
        float &rotation_,
        float &angularVel_)
{
    rotation_ = orientation_;

    angularVel_ =  IBodyInverse * angularMom_.z;
}


void
RigidBody2D::SetForce(const glm::vec2 &force_)
{
    force.x = force_.x;
    force.y = force_.y;
}

void
RigidBody2D::AddForce(const glm::vec2 &force_)
{
    force.x += force_.x;
    force.y += force_.y;
}

glm::vec2 RigidBody2D::GetForce() const
{
    return force;
}

void
RigidBody2D::SetTorque(const glm::vec2 &torque_)
{
    torque.x = torque_.x;
    torque.y = torque_.y;
}

void
RigidBody2D::AddTorque(const glm::vec2 &torque_)
{
    torque.x += torque_.x;
    torque.y += torque_.y;
}

glm::vec2 RigidBody2D::GetTorque() const
{
    return glm::vec2(torque.x, torque.y);
}

float
RigidBody2D::GetOrientation_() const
{
    return orientation;
}

