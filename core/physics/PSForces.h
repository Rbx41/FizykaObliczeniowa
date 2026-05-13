/*!
  \brief Generic force for particle system
  \details Interface of PSForce class
  \author Tomasz Karpiuk
  \date 25-10-2019
  \copyright GNU Public License.
*/

#ifndef PSFORCES_H
#define PSFORCES_H

#include "../../../thirdparty/glm/glm.hpp"
#include "PSParticles.h"

class PSForce {
public:
  ~PSForce(){}
  virtual bool TestForce(glm::vec3& objPosition) = 0;
  virtual glm::vec3 GetForce(size_t numPar_, PSParticles* particles_) = 0;
};

class PSConstantForce : public PSForce
{
private:
  glm::vec3 position;
  float radius;
  glm::vec3 force;

public:
  PSConstantForce(glm::vec3 position_, float radius_, glm::vec3 force_);

  bool TestForce(glm::vec3& force_);
  glm::vec3 GetForce(size_t numPar_, PSParticles* particles_);
};


#endif
