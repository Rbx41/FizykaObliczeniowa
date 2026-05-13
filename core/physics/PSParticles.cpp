/*!
  \brief Conatainer with particles for particle system
  \details Implementation of PSParticles class being the particle container
  \author Tomasz Karpiuk
  \date 25-10-2019
  \copyright GNU Public License.
*/

#include "PSParticles.h"
#include <algorithm>

PSParticles::PSParticles(size_t max_)
: max(max_), countAlive(0)
{
  sMassI = new float[max];
  cMassI = new float[max];
  fMassI = new float[max];
  sPosition = new glm::vec3[max];
  cPosition = new glm::vec3[max];
  fPosition = new glm::vec3[max];
  sVelocity = new glm::vec3[max];
  cVelocity = new glm::vec3[max];
  fVelocity = new glm::vec3[max];
  acceleration = new glm::vec3[max];
  sScale = new glm::vec3[max];
  cScale = new glm::vec3[max];
  fScale = new glm::vec3[max];
  sColor = new glm::vec3[max];
  cColor = new glm::vec3[max];
  fColor = new glm::vec3[max];
  sOrientation = new glm::quat[max];
  cOrientation = new glm::quat[max];
  fOrientation = new glm::quat[max];
  sCharge = new float[max];
  cCharge = new float[max];
  fCharge = new float[max];
  lifespan = new float[max];
  maxLifespan = new float[max];
  gravity = new bool[max];
  alive = new bool[max];

  Reset();
}

PSParticles::~PSParticles()
{
  delete [] sMassI;
  delete [] cMassI;
  delete [] fMassI;
  delete [] sPosition;
  delete [] cPosition;
  delete [] fPosition;
  delete [] sVelocity;
  delete [] cVelocity;
  delete [] fVelocity;
  delete [] acceleration;
  delete [] sScale;
  delete [] cScale;
  delete [] fScale;
  delete [] sColor;
  delete [] cColor;
  delete [] fColor;
  delete [] sOrientation;
  delete [] cOrientation;
  delete [] fOrientation;
  delete [] sCharge;
  delete [] cCharge;
  delete [] fCharge;
  delete [] lifespan;
  delete [] maxLifespan;
  delete [] gravity;
  delete [] alive;
}

void
PSParticles::Reset()
{
  for ( size_t i = 0; i < max; i++ ){
    ResetParticle(i);
  }
  countAlive = 0;
}

void
PSParticles::ResetParticle(size_t i_)
{
  sMassI[i_] = 1.f;
  cMassI[i_] = 1.f;
  fMassI[i_] = 1.f;
  sPosition[i_] = glm::vec3(0.f, 0.f, 0.f);
  cPosition[i_] = glm::vec3(0.f, 0.f, 0.f);
  fPosition[i_] = glm::vec3(0.f, 0.f, 0.f);
  sVelocity[i_] = glm::vec3(0.f, 0.f, 0.f);
  cVelocity[i_] = glm::vec3(0.f, 0.f, 0.f);
  fVelocity[i_] = glm::vec3(0.f, 0.f, 0.f);
  acceleration[i_] = glm::vec3(0.f, 0.f, 0.f);
  sScale[i_] = glm::vec3(0.f, 0.f, 0.f);
  cScale[i_] = glm::vec3(0.f, 0.f, 0.f);
  fScale[i_] = glm::vec3(0.f, 0.f, 0.f);
  sColor[i_] = glm::vec3(0.f, 0.f, 0.f);
  cColor[i_] = glm::vec3(0.f, 0.f, 0.f);
  fColor[i_] = glm::vec3(0.f, 0.f, 0.f);
  sOrientation[i_] = glm::quat(0.f, 0.f, 0.f, 0.f);
  cOrientation[i_] = glm::quat(0.f, 0.f, 0.f, 0.f);
  fOrientation[i_] = glm::quat(0.f, 0.f, 0.f, 0.f);
  sCharge[i_] = 0.f;
  cCharge[i_] = 0.f;
  fCharge[i_] = 0.f;
  lifespan[i_] = 0.f;
  maxLifespan[i_] = 0.f;
  alive[i_] = false;
  gravity[i_] = false;
}

void
PSParticles::Enable(size_t i_)
{
  if ( countAlive >= max ) return;
  alive[i_] = true;
  Swap(i_, countAlive);
  countAlive++;
}

void
PSParticles::Disable(size_t i_)
{
  if ( countAlive <= 0 ) return;
  ResetParticle(i_);
  Swap(i_, countAlive - 1);
  countAlive--;
}

void
PSParticles::Swap(size_t first, size_t second)
{
  std::swap(sMassI[first], sMassI[second]);
  std::swap(cMassI[first], cMassI[second]);
  std::swap(fMassI[first], fMassI[second]);
  std::swap(sPosition[first], sPosition[second]);
  std::swap(cPosition[first], cPosition[second]);
  std::swap(fPosition[first], fPosition[second]);
  std::swap(sVelocity[first], sVelocity[second]);
  std::swap(cVelocity[first], cVelocity[second]);
  std::swap(fVelocity[first], fVelocity[second]);
  std::swap(acceleration[first], acceleration[second]);
  std::swap(sScale[first], sScale[second]);
  std::swap(cScale[first], cScale[second]);
  std::swap(fScale[first], fScale[second]);
  std::swap(sColor[first], sColor[second]);
  std::swap(cColor[first], cColor[second]);
  std::swap(fColor[first], fColor[second]);
  std::swap(sOrientation[first], sOrientation[second]);
  std::swap(cOrientation[first], cOrientation[second]);
  std::swap(fOrientation[first], fOrientation[second]);
  std::swap(lifespan[first], lifespan[second]);
  std::swap(maxLifespan[first], maxLifespan[second]);
  std::swap(alive[first], alive[second]);
  std::swap(gravity[first], gravity[second]);
  std::swap(sCharge[first], sCharge[second]);
  std::swap(cCharge[first], cCharge[second]);
  std::swap(fCharge[first], fCharge[second]);
}
