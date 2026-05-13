/*!
  \brief Generic particle property generator for particle system
  \details Interface of PSGenerator class
  \author Tomasz Karpiuk
  \date 25-10-2019
  \copyright GNU Public License.
*/

#ifndef PSGENERATOR_H
#define PSGENERATOR_H

#include "PSParticles.h"

class PSEmitter;

/*
  Core abstract generator
*/
class PSGenerator {
public:
  virtual ~PSGenerator(){}
  virtual void Generate(
    PSEmitter* emitter_,
		PSParticles* particles_,
		size_t from_, size_t to_
  ) = 0;
};

/*
  Uniform generator
*/
class PSUniformGenerator : public PSGenerator
{
private:
  bool Gravity;
  float MassI;
  float Lifespan;
  glm::vec3 Scale;
  glm::vec3 Color;
  glm::quat Orientation;
  float Charge;
public:
  PSUniformGenerator(
    bool gravity_ = false, float massI_ = 1.,
    float lifespan_ = 3.,
    glm::vec3 scale_ = glm::vec3(0.1, 0.1, 0.1),
    glm::vec3 color_ = glm::vec3(0.8, 0.8, 0.8),
    glm::quat orientation_ =
    glm::quat(1., 0., 0., 0.),
    float charge_ = 0.
  );

  void Generate(
    PSEmitter* emitter_,
    PSParticles* particles_,
    size_t from_, size_t to_
  );
};

/*
  Random velocity generator
*/
class PSRandomVelocityGenerator : public PSGenerator
{
public:
  PSRandomVelocityGenerator(
    glm::vec3 from_ = glm::vec3(-1., -1., -1.),
    glm::vec3 to_ = glm::vec3(1., 1., 1.)
  );

  void Generate(
    PSEmitter* emitter_,
    PSParticles* particles_,
    size_t from_, size_t to_
  );

private:
  glm::vec3 from;
  glm::vec3 to;
};



class PSRandomScaleGenerator : public PSGenerator
{
public:
    PSRandomScaleGenerator(
        glm::vec3 from_ = glm::vec3(1., 1., 1.),
        glm::vec3 to_ = glm::vec3(1., 1., 1.)
    );

    void Generate(
        PSEmitter* emitter_,
        PSParticles* particles_,
        size_t from_, size_t to_
    );

private:
    glm::vec3 from;
    glm::vec3 to;
};






/*
  Point generator
*/
class PSPointGenerator : public PSGenerator
{
public:
  void Generate(
    PSEmitter* emitter_,
    PSParticles* particles_,
    size_t from_, size_t to_
  );
};

#endif
