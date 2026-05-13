/*!
  \brief Conatainer with particles for particle system
  \details Interface of PSParticles class being the particle container
  \author Tomasz Karpiuk
  \date 25-10-2019
  \copyright GNU Public License.
*/

#ifndef PSPARTICLES_H
#define PSPARTICLES_H

#include "../../../thirdparty/glm/glm.hpp"
#include "../../../thirdparty/glm/gtc/quaternion.hpp"

class PSParticles {
public:
  size_t max;
  float* sMassI; //!< start mass inverse table
  float* cMassI; //!< current mass inverse table
  float* fMassI; //!< final mass inverse table
  glm::vec3* sPosition; //!< start position table
  glm::vec3* cPosition; //!< current position table
  glm::vec3* fPosition; //!< final position table
  glm::vec3* sVelocity; //!< start valocity table
  glm::vec3* cVelocity; //!< current valocity table
  glm::vec3* fVelocity; //!< final valocity table
  glm::vec3* acceleration; //!< acceleration table
  glm::vec3* sScale; //!< start scale table
  glm::vec3* cScale; //!< current scale table
  glm::vec3* fScale; //!< end scale table
  glm::vec3* sColor; //!< start color table
  glm::vec3* cColor; //!< current color table
  glm::vec3* fColor; //!< end color table
  glm::quat* sOrientation; //!< start orientation table
  glm::quat* cOrientation; //!< current orientation table
  glm::quat* fOrientation; //!< final orientation table
  float* sCharge; //!< start charge table
  float* cCharge; //!< curent charge table
  float* fCharge; //!< final charge table
  float* lifespan; //!< current time of life table
  float* maxLifespan; //!< maximum time of life table
  bool* gravity; //!< gravity on-off table
  bool* alive; //!< alive particles table
  size_t countAlive; //!< number of alive particles

  PSParticles(size_t max_ = 1000);
  ~PSParticles();
  void Reset();
  void ResetParticle(size_t i_);
  void Enable(size_t i_);
  void Disable(size_t i_);
  void Swap(size_t first, size_t second);
};

#endif
