/*!
  \brief Klasa reprezentująca pole siły grawitacyjnej jednorodnej
  \details Interfejs klasy GravityForceField, która reprezentuje pole
  siły grawitacyjnej jednorodnej
  \author Tomasz Karpiuk
  \date 17-01-2019
  \copyright GNU Public License.
*/

#ifndef CONSTANT_FORCE_FIELD_H
#define CONSTANT_FORCE_FIELD_H

#include "ForceField.h"
#include "../../../thirdparty/glm/glm.hpp"

class ConstantForceField : public ForceField
{
protected:
  glm::vec3 g; //!< przyspieszenie ziemskie
public:

  ConstantForceField(
		glm::vec3 position_ = {0., 0., 0.}, /*!< położenie źródła
						       siły */
		glm::vec3 g_ = {0., -9.80665, 0.} /*!< wartość przyspieszenia
						     ziemskiego */
		);
  virtual ~ConstantForceField();
  virtual glm::vec3 GetForce(
			      Physical& phys_
			      );
};

#endif
