#ifndef COLLISION_STRUCTS_H
#define COLLISION_STRUCTS_H

#include "../../../thirdparty/glm/glm.hpp"

  /*!
    \details Struktura Contact przechowuje dane dotyczące pojedynczego
    punktu kontaktowego w zderzeniu dwóch obiektów.
    Dane te mogą być potem wykorzystane do rozwiązania zderzenia. To znaczy
    do znalezienia położenia i prędkości tych obiektów po zderzeniu.
  */
  struct Contact
  {
    glm::vec3 position; //!< położenie kontaktu we współrzędnych świata
    glm::vec3 normal; //!< kierunek zderzenia
    float depth; //!< głębokość penetracji do jakiej doszło podczas zderzenia
  };

  struct Sphere {
    // Sphere center
    glm::vec3 c;
    // Sphere radius
    float r;
  };

  struct HalfSpace {
    // Plane normal. Points x on the plane satisfy Dot(n,x) = d
    glm::vec3 n;
    // d = Dot(n,p) for a given point p on the plane
    float d;
  };

  // Box parallel to axis in min-max representation
  struct AABB {
    // Minimal vertex
    glm::vec3 min;
    // Maximal vertex
    glm::vec3 max;
  };

#endif
