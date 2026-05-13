/*!
  \brief Klasa reprezentująca masę punktową
  \details Klasa Particle reprezentująca masę punktową
  \author Tomasz Karpiuk
  \date 25-10-2019
  \copyright GNU Public License.
*/

#ifndef PARTICLE_H
#define PARTICLE_H

#include "Physical.h"
#include "../../../thirdparty/glm/glm.hpp"

class Particle : public Physical
{
protected:
  float mass;//!< Masa
  glm::vec3 position;//!< Położenie
  glm::vec3 velocity;//!< Prędkość
  glm::vec3 acceleration;//!< Przyspieszenie
  float massInverse;//!< Odwrotność masy
  float restitution;/*!< Współczynnik odzyskania prędkości po odbiciu.
                         Wartość 1.0 oznacza odbicie całkowicie sprężyste.
                         Wartość 0.0 oznacza odbicie całkowicie niesprężyste.
                        Watrości pośrednie coś pomiędzy. Wartości większe niż
                        1.0 dodanie energii.
                    */
  float dFriction;//!< Współczynnik tarcia dynamicznego czyli gdy masa się porusza
  float sFriction;//!< Współczynnik tarcia statycznego czyli gdy masa spoczywa
  float charge;//!< Ładunek
  float damping;//!< Współczynnik tłumienia prędkości w celu stabilizacji numeryki

public:
  Particle(
	  float mass_ = 1.,
	  glm::vec3 position_ = {0., 0., 0.},
	  glm::vec3 velocity_ = {0., 0., 0.},
	  float restitution_ = 1.,
	  float dFriction_ = 0.,
	  float sFriction_ = 0.,
	  float charge_ = 0.,
	  float damping_ = 1.
	);

  virtual ~Particle() {};

  virtual void Update(float dt_) {};

  void SetPosition(const glm::vec3 &position_)
  { position = position_; }

  void AddPosition(const glm::vec3 &position_)
  { position += position_; }

  virtual glm::vec3 GetPosition() const
  { return position; }

  void SetMass(float mass_)
  {
    assert( mass_ > 0. );
    mass = mass_;
    massInverse = 1. / mass_;
  }

  void AddMass(float mass_)
  {
    mass += mass_;
    assert( mass > 0. );
    massInverse = 1. / mass;
  }

  float GetMass() const
  { return mass; }

  float GetMassInverse() const
  { return massInverse; }

  void SetInfMass()
  { massInverse = 0.; }

  void SetVelocity(const glm::vec3 &velocity_)
  { velocity = velocity_; }

  void AddVelocity(const glm::vec3 &velocity_)
  { velocity += velocity_; }

  virtual glm::vec3 GetVelocity() const
  { return velocity; }

  void SetCharge(float charge_)
  { charge += charge_; }

  void AddCharge(float charge_)
  { charge += charge_; }

  float GetCharge() const
  { return charge; }

  void SetAcceleration(const glm::vec3 &acceleration_)
  { acceleration = acceleration_; }

  void AddAcceleration(const glm::vec3 &acceleration_)
  { acceleration += acceleration_; }

  glm::vec3 GetAcceleration() const
  { return acceleration; }

  void SetDamping(float damping_)
  {
    damping = damping_;
    if( damping < 0. ) damping = 0.;
    if( damping > 1. ) damping = 1.;
  }

  void AddDamping(float damping_)
  {
    damping += damping_;
    if( damping < 0. ) damping = 0.;
    if( damping > 1. ) damping = 1.;
  }

  float GetDamping() const
  { return damping; }

  void SetRestitution(float restitution_)
  {
    restitution = restitution_;
    if( restitution < 0. ) restitution = 0.;
  }

  void AddRestitution(float restitution_)
  {
    restitution += restitution_;
    if( restitution < 0. ) restitution = 0.;
  }

  float GetRestitution() const
  { return restitution; }

  void SetDFriction(float friction_)
  {
    dFriction = friction_;
    if( dFriction < 0. ) dFriction = 0.;
  }

  void AddDFriction(float friction_)
  {
    dFriction += friction_;
    if( dFriction < 0. ) dFriction = 0.;
  }

  float GetDFriction() const
  { return dFriction; }

  void SetSFriction(float friction_)
  {
    sFriction = friction_;
    if( sFriction < 0. ) sFriction = 0.;
  }

  void AddSFriction(float friction_)
  {
    sFriction += friction_;
    if( sFriction < 0. ) sFriction = 0.;
  }

  float GetSFriction() const
  { return sFriction; }

};

#endif
