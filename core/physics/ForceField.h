/*!
  \brief Klasa reprezentująca ogólne pole sił.
  \details Klasa reprezentująca ogólne pole sił.
  \author Tomasz Karpiuk
  \date 03-12-2019
  \copyright GNU Public License.
*/

#ifndef FORCE_FIELD_H
#define FORCE_FIELD_H

#include "Physical.h"
#include "../../../thirdparty/glm/glm.hpp"

class ForceField : public Physical {
protected:
  glm::vec3 position;//!< Położenie środka pola siły
  glm::vec3 force;//!< Zwracana wartość siły
  bool genTorque;/*!< Jeśli genTorque jest true to wyliczny jest również
                      moment siły
                  */
public:
  ForceField(
	  glm::vec3 position_ = {0., 0., 0.},
	  glm::vec3 force_    = {0., 0., 0.},
	  bool genTorque_ = false
	);
  virtual ~ForceField();
  virtual void Update(float dt_);
  virtual glm::vec3 GetPosition() const;
  virtual glm::vec3 GetForce(Physical& phys_);
  bool GetGenTorque() const;
  void SetGenTorque(bool genTorque_);
  virtual glm::vec3 GetTorque(Physical& phys_) const;
};

#endif
