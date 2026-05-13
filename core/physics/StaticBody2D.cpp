/*
  Utworzono 15-11-2018 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gry Phrank.
  Implementacja klasy StaticBody2D.
  Masa punktowa.
*/

#include "StaticBody2D.h"
#include <assert.h>
#include <iostream>
#include "../../../thirdparty/glm/gtc/matrix_transform.hpp"

StaticBody2D::StaticBody2D(
		     glm::vec2 position_
		     )
    : Physical(POT_STATIC_BODY2D)

{
    position = position_;
}
    
