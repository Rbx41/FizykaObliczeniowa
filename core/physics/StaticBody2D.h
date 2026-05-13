/*!
  \brief Klasa reprezentująca masę punktową
  \details Klasa Particle reprezentująca masę punktową
  \author Tomasz Karpiuk
  \date 25-10-2019
  \copyright GNU Public License.
*/

#ifndef STATICBODY2D_H
#define STATICBODY2D_H

#include "Physical.h"
#include "../../../thirdparty/glm/glm.hpp"

class StaticBody2D : public Physical
{
protected:
  glm::vec2 position;//!< Położenie
  float massInverse = 0.f;//!< Odwrotność masy

public:
  float velDamping; 
  StaticBody2D(
	  glm::vec2 position_ = {0., 0.}
	);

    ~StaticBody2D() {};

    void Update(float dt_) {};

  void SetPosition(const glm::vec2 &position_)
  { position = position_; }

  void AddPosition(const glm::vec2 &position_)
  { position += position_; }

  glm::vec3 GetPosition() const
  { return {position.x, position.y, 0.f}; }


  float GetMassInverse() const
  { return massInverse; }




};

#endif
