/*
  Utworzono 28-11-2018 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Interfejs klasy Physical.
  Jest to bazowy składnik komponentu fizycznego.
*/

#ifndef PHYSICAL_H
#define PHYSICAL_H

#include "PhysicalType.h"
#include "../../../thirdparty/glm/glm.hpp"
#include "../../../thirdparty/glm/gtc/quaternion.hpp"

class Physical
{
protected:
  PhysicalType type;
public:
  Physical(PhysicalType type_);
  virtual ~Physical();
  PhysicalType GetType() const;
  virtual void Update(float dt_) = 0;
  virtual glm::vec3 GetPosition() const = 0;
  virtual glm::quat GetOrientation() const;
  virtual glm::vec3 GetVelocity() const;
  virtual float GetMass() const;
};

#endif
