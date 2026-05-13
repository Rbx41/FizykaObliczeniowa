#ifndef RIGID_BODY_H
#define RIGID_BODY_H

#include "Particle.h"
#include "../../../thirdparty/glm/glm.hpp"
#include "../../../thirdparty/glm/gtc/quaternion.hpp"

class RigidBody : public Particle
{
public:
    glm::mat3 IBody; //!< tensor bezwładności we współrzędnych modelowania
    glm::quat orientation;  /*!< orientacja wyrażona za pomocą kwaternionu
            jednostkowego reprezentującego obrót w przestrzeni
            świata q = (w, x, y, z)
            */
    glm::vec3 angularVel; //!< prędkość kątowa
    glm::mat3 IBodyInverse; /*!< odwrotność tensora bezwładności we współrzędnych modelowania */
    
    float angDamping; /*<! współczynnik tłumienia w całkowaniu numerycznym dla prędkości kątowej */      
    

    glm::mat3 rotation; //!< macierz obrotu
    glm::vec3 angularMom; //!< moment pędu
    glm::vec3 force; //!< suma sił działająca na bryłe sztywną
    glm::vec3 torque; //!< suma momentów sił działających na bryłe sztywną

public:
    RigidBody(
        float mass = 1.f,
        glm::mat3 IBody_ = {  {1.f , 0.f ,0.f}, {0.f , 1.f ,0.f}, {0.f , 0.f ,1.f}  },
        glm::vec3 position_ = {0.f, 0.f, 0.f},
        glm::quat orientation_ = {1.f, 0.f , 0.f, 0.f},
        glm::vec3 velocity_ = {0.f , 0.f, 0.f},
        glm::vec3 angularVel = {0.f, 0.f, 0.f},
        float restitution = 1.f,
        float dFriction = 0.f,
        float sFriction_ = 0.f,
        float charge_ = 0.f,
        float damping = 1.f,
        float angDamping_ = 1.f
    );
    virtual ~RigidBody();
    virtual void Update(float dt_);
    void Convert(const glm::quat &orientation_,
            const glm::vec3 &angularMom_,
            glm::mat3 &rotation_,
            glm::vec3 &angularVel_);
    void SetForce(const glm::vec3 &force_);
    void AddForce(const glm::vec3 &force_);
    glm::vec3 GetForce() const;
    void SetTorque(const glm::vec3 &torque_);
    void AddTorque(const glm::vec3 &torque_);
    glm::vec3 GetTorque() const;
    virtual glm::quat GetOrientation() const;


};





#endif