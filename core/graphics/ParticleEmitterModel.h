/*
  Utworzono 08-11-2020 przez Tomasz Karpiuk.
*/
#ifndef PARTICLE_EMITTER_MODEL_H
#define PARTICLE_EMITTER_MODEL_H

#include "MultiModel.h"
#include "../physics/PSEmitter.h"

class ParticleEmitterModel : public MultiModel
{
protected:
  PSEmitter *emitter;

public:
  ParticleEmitterModel(
    Model *model_ = nullptr,
    PSEmitter *emitter_ = nullptr
	);
  virtual ~ParticleEmitterModel();
};

#endif
