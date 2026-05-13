/*!
  \brief Particle emitter for particle system
  \details Interface of TPSEmitter class
  \author Tomasz Karpiuk
  \date 25-10-2019
  \copyright GNU Public License.
*/

#include "PSEmitter.h"


PSEmitter::PSEmitter(const glm::vec3& position_, size_t max_)
: Physical(POT_PARTICLE_EMITTER), emitRate(0),
  position(position_), accumulator(0.f)
{
particles = new PSParticles(max_);
PSUpdater* updater = new PSLifespanUpdater;
updaters.push_back(updater);
updater = new PSForceUpdater;
updaters.push_back(updater);
updater = new PSSpatialUpdater;
updaters.push_back(updater);
}

PSEmitter::~PSEmitter()
{}

void
PSEmitter::Update(float dt_)
{
  if( !generators.empty() ){
    accumulator += dt_ * emitRate;
    if( accumulator >= 1.f ){
      int num_particles = (int)accumulator;
      accumulator -= num_particles;
      size_t from = particles->countAlive;
      size_t to = from + num_particles - 1;
      for( auto generator : generators )
        generator->Generate(this, particles, from, to);
      for( size_t i = from; i <= to; i++ )
        particles->Enable(i);
    }
  }

  for( auto updater : updaters )
    updater->Update(dt_, particles);
}

void
PSEmitter::SetPosition(const glm::vec3& position_)
{
  position = position_;
}

glm::vec3
PSEmitter::GetPosition() const
{
  return position;
}

void
PSEmitter::SetEmitRate(size_t emitRate_)
{
  emitRate = emitRate_;
}

size_t
PSEmitter::GetEmitRate() const
{
  return emitRate;
}

void
PSEmitter::AddGenerator(PSGenerator* generator_)
{
  generators.push_back(generator_);
}

void
PSEmitter::AddUpdater(PSUpdater* updater_)
{
  updaters.push_back(updater_);
}

void
PSEmitter::AddForce(PSForce* force_)
{
  forces.push_back(force_);
}

void
PSEmitter::ApplyForces()
{
  ((PSForceUpdater*)updaters[1])->AddApplicators(&forces);
}

PSParticles*
PSEmitter::GetParticles() const
{
  return particles;
}
