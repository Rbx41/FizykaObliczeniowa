/*!
  \brief Generic particle property updater for particle system
  \details Interface of PSUpdater class
  \author Tomasz Karpiuk
  \date 10-11-2019
  \copyright GNU Public License.
*/

#ifndef PSUPDATER_H
#define PSUPDATER_H

#include "PSParticles.h"
#include "PSForces.h"
#include <vector>

/*
  Core abstract updater
*/
class PSUpdater {
public:
  virtual ~PSUpdater(){}
  virtual void Update(float dt, PSParticles* particles_) = 0;
};

/*
  Lifespan updater
*/
class PSLifespanUpdater : public PSUpdater
{
public:
  virtual void Update(float dt, PSParticles* particles_);
};

/*
  Force updater
*/
class PSForceUpdater : public PSUpdater
{
private:
  using ForceList = std::vector<PSForce*>;

    float gravityConst;
    ForceList* applicators;

public:
  PSForceUpdater(float gravityConst_ = 9.80665);
  virtual void Update(float dt, PSParticles* particles_);
  void AddApplicators(ForceList* applicators_);
};

/*
  Spatial updater
*/
class PSSpatialUpdater : public PSUpdater {
public:
  virtual void Update(float dt, PSParticles* particles_);
};

#endif
