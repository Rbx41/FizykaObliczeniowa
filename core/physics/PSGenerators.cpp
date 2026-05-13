/*!
  \brief Particle properties generator for particle system.
  \details PSUniformGenerator generates uniform particle properties
    with exeption of positions and velocities.
  \author Tomasz Karpiuk
  \date 15-11-2019
  \copyright GNU Public License.
*/

#include "PSGenerators.h"
#include "PSEmitter.h"

/*
  Uniform generator
*/





PSUniformGenerator::PSUniformGenerator(
  bool gravity_, float massI_,
  float lifespan_,
  glm::vec3 scale_,
	glm::vec3 color_,
  glm::quat orientation_,
  float charge_
)
: Gravity(gravity_), MassI(massI_),
  Lifespan(lifespan_),
  Scale(scale_), Color(color_),
  Orientation(orientation_),
  Charge(charge_)
{}

void
PSUniformGenerator::Generate(
  PSEmitter* emitter_,
  PSParticles* particles_,
	size_t from_, size_t to_)
{
    bool* gravity = particles_->gravity;
    for( size_t i = from_; i <= to_; i++ ){
      gravity[i] = Gravity;
    }
    float* rtmp = particles_->maxLifespan;
    for( size_t i = from_; i <= to_; i++ ){
      rtmp[i] = Lifespan;
    }
    rtmp = particles_->sMassI;
    for( size_t i = from_; i <= to_; i++ ){
      rtmp[i] = MassI;
    }
    rtmp = particles_->cMassI;
    for( size_t i = from_; i <= to_; i++ ){
      rtmp[i] = MassI;
    }
    rtmp = particles_->fMassI;
    for( size_t i = from_; i <= to_; i++ ){
      rtmp[i] = MassI;
    }
    glm::vec3* vtmp = particles_->sScale;
    for( size_t i = from_; i <= to_; i++ ){
      vtmp[i] = Scale;
    }
    vtmp = particles_->cScale;
    for( size_t i = from_; i <= to_; i++ ){
      vtmp[i] = Scale;
    }
    vtmp = particles_->fScale;
    for( size_t i = from_; i <= to_; i++ ){
      vtmp[i] = Scale;
    }
    vtmp = particles_->sColor;
    for( size_t i = from_; i <= to_; i++ ){
      vtmp[i] = Color;
    }
    vtmp = particles_->cColor;
    for( size_t i = from_; i <= to_; i++ ){
      vtmp[i] = Color;
    }
    vtmp = particles_->fColor;
    for( size_t i = from_; i <= to_; i++ ){
      vtmp[i] = Color;
    }
    rtmp = particles_->sCharge;
    for( size_t i = from_; i <= to_; i++ ){
      rtmp[i] = Charge;
    }
    rtmp = particles_->cCharge;
    for( size_t i = from_; i <= to_; i++ ){
      rtmp[i] = Charge;
    }
    rtmp = particles_->fCharge;
    for( size_t i = from_; i <= to_; i++ ){
      rtmp[i] = Charge;
    }
    glm::quat* qtmp = particles_->sOrientation;
    for( size_t i = from_; i <= to_; i++ ){
      qtmp[i] = Orientation;
    }
    qtmp = particles_->cOrientation;
    for( size_t i = from_; i <= to_; i++ ){
      qtmp[i] = Orientation;
    }
    qtmp = particles_->fOrientation;
    for( size_t i = from_; i <= to_; i++ ){
      qtmp[i] = Orientation;
    }
}

/*
  Random velocity generator
*/
PSRandomVelocityGenerator::PSRandomVelocityGenerator(
  glm::vec3 from_,
  glm::vec3 to_
)
  : from(from_), to(to_)
{}

void
PSRandomVelocityGenerator::Generate(
  PSEmitter* emitter_,
  PSParticles* particles_,
  size_t from_, size_t to_
)
{
  glm::vec3* velocity = particles_->cVelocity;
  for( size_t i = from_; i <= to_; i++ ){
    glm::vec3 target = {
      from.x + (rand()/(float)RAND_MAX) * (to.x - from.x),
      from.y + (rand()/(float)RAND_MAX) * (to.y - from.y),
      from.z + (rand()/(float)RAND_MAX) * (to.z - from.z)
    };
    velocity[i] = target;
  }
}




void
PSPointGenerator::Generate(
    PSEmitter* emitter_,
    PSParticles* particles_,
        size_t from_, size_t to_)
{
    glm::vec3* position = particles_->cPosition;
    glm::vec3 center = emitter_->GetPosition();
    for ( size_t i = from_; i <= to_; i++)
        position[i] = center;
}

PSRandomScaleGenerator::PSRandomScaleGenerator(
  glm::vec3 from_,
  glm::vec3 to_
)
: from(from_), to(to_)
{}

void
PSRandomScaleGenerator::Generate(
    PSEmitter* emitter_,
    PSParticles* particles_,
    size_t from_, size_t to_
)
{
    glm::vec3* scale = particles_->cScale;
    for (size_t i = from_; i <= to_; i++)
    {
        glm::vec3 target = {
            from.x + (rand()/(float)RAND_MAX * (to.x - from.x)),
            from.y + (rand()/(float)RAND_MAX * (to.y - from.y)),
            from.z + (rand()/(float)RAND_MAX * (to.z - from.z)),
        };
        scale[i] = target;
    }
    
    // glm::vec3* position = particles_->cPosition;
    // glm::vec3 center = emitter_->GetPosition();
    // for ( size_t i = from_; i <= to_; i++)
    //     position[i] = center;
}



