/*!
  \brief Particle emitter for particle system
  \details Interface of PSEmitter class
  \author Tomasz Karpiuk
  \date 25-10-2019
  \copyright GNU Public License.
*/

#ifndef PSEMITTER_H
#define PSEMITTER_H

#include "Physical.h"
#include "PSParticles.h"
#include "PSGenerators.h"
#include "PSUpdaters.h"
#include "PSForces.h"
#include <vector>

class PSEmitter : public Physical
{
private:
  using GeneratorList =
    std::vector<PSGenerator*>;
  using UpdaterList =
    std::vector<PSUpdater*>;
  using ForceList =
    std::vector<PSForce*>;

public:
  PSParticles* particles;

private:
  GeneratorList generators;
  UpdaterList updaters;
  ForceList forces;
  size_t emitRate;
  glm::vec3 position;
  float accumulator;

public:
  PSEmitter(const glm::vec3& position_, size_t max_ = 1000);
  ~PSEmitter();
  void Update(float dt_);
  void SetPosition(const glm::vec3& position_);
  glm::vec3 GetPosition() const;
  void SetEmitRate(size_t emitRate_);
  size_t GetEmitRate() const;
  void AddGenerator(PSGenerator* generator_);
  void AddUpdater(PSUpdater* updater_);
  void AddForce(PSForce* force_);
  void ApplyForces();
  PSParticles* GetParticles() const;

};

#endif
