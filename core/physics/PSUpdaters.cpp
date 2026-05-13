/*!
  \brief Lifespan particle property updater for particle system
  \details Implementation of PSLifespanUpdater class
  \author Tomasz Karpiuk
  \date 10-11-2019
  \copyright GNU Public License.
*/

#include "PSUpdaters.h"

/*
  PSLifespanUpdater
*/
void
PSLifespanUpdater::Update(float dt, PSParticles* particles_)
{
  float* lifespan = particles_->lifespan;
  float* maxLifespan = particles_->maxLifespan;
  size_t countAlive = particles_->countAlive;
  for( size_t i = 0; i < countAlive; )
  {
    lifespan[i] += dt;
    if ( lifespan[i] < maxLifespan[i] ){
	    i++;
	    continue;
    }
    particles_->Disable(i);
  }
}

/*
  PSForceUpdater
*/
PSForceUpdater::PSForceUpdater(float gravityConst_)
  : gravityConst(gravityConst_), applicators(nullptr)
{}

void
PSForceUpdater::Update(float dt, PSParticles* particles_)
{
  glm::vec3* acceleration = particles_->acceleration;
  float* massI = particles_->cMassI;
  bool* gravity = particles_->gravity;
  size_t countAlive = particles_->countAlive;
  for( size_t i = 0; i < countAlive; i++ ){
    acceleration[i].x = 0.f;
    if( gravity[i] ){
      acceleration[i].y = -gravityConst;
    } else {
      acceleration[i].y = 0.f;
    }
    acceleration[i].z = 0.f;
  }

  if( !applicators ) return;
  glm::vec3* position = particles_->cPosition;
  for( size_t i = 0; i < countAlive; i++ ){
    for( auto& force : *applicators ){
      if( force->TestForce(position[i]) ){
        acceleration[i] += force->GetForce(i,particles_) * massI[i];
      }
    }
  }
}

void
PSForceUpdater::AddApplicators(ForceList* applicators_)
{
  applicators = applicators_;
}

/*
  PSSpatialUpdater
*/
void
PSSpatialUpdater::Update(float dt, PSParticles* particles_)
{
  glm::vec3* velocity = particles_->cVelocity;
  glm::vec3* acceleration = particles_->acceleration;
  size_t countAlive = particles_->countAlive;
  for( size_t i = 0; i < countAlive; i++ )
    velocity[i] += acceleration[i] * dt;
  glm::vec3* position = particles_->cPosition;
  for( size_t i = 0; i < countAlive; i++ )
    position[i] += velocity[i] * dt;
}
