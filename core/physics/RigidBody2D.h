#ifndef RIGID_BODY2D_H
#define RIGID_BODY2D_H

#include "Particle.h"
#include "../../../thirdparty/glm/glm.hpp"
#include "../../../thirdparty/glm/gtc/quaternion.hpp"

class RigidBody2D : public Particle
{
public:

    float IBody; //!< tensor bezwładności we współrzędnych modelowania
    
    float orientation;
    float angularVel; //!< prędkość kątowa
    float IBodyInverse; /*!< odwrotność tensora bezwładności we współrzędnych modelowania */
    
    float angDamping; /*<! współczynnik tłumienia w całkowaniu numerycznym dla prędkości kątowej */      
    float velDamping; /*<! współczynnik tłumienia w całkowaniu numerycznym dla prędkości liniowej */

    float rotation; //!< macierz obrotu
    glm::vec3 angularMom; //!< moment pędu
    glm::vec2 force; //!< suma sił działająca na bryłe sztywną
    glm::vec3 torque; //!< suma momentów sił działających na bryłe sztywną

public:
    RigidBody2D(
        float mass = 1.f,
        float IBody_ = 1.f,
        glm::vec2 position_ = {0.f, 0.f},
        float orientation_ = 0.f,
        glm::vec2 velocity_ = {0.f, 0.f},
        float angularVel = M_PI,
        float restitution = 1.f,
        float dFriction = 0.f,
        float sFriction_ = 0.f,
        float charge_ = 0.f,
        float damping = 1.f,
        float angDamping_ = 1.f,
        float velDamping_ = 1.5f
        
    );
    virtual ~RigidBody2D();
    virtual void Update(float dt_);
    void Convert(const float &orientation_,
        const glm::vec3 &angularMom_,
        float &rotation_,
        float &angularVel_);
    void SetForce(const glm::vec2 &force_);
    void AddForce(const glm::vec2 &force_);
    glm::vec2 GetForce() const;
    void SetTorque(const glm::vec2 &torque_);
    void AddTorque(const glm::vec2 &torque_);
    glm::vec2 GetTorque() const;
    virtual float GetOrientation_() const; 

};



#endif