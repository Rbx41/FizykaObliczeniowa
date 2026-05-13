/*!
  \brief Interfejs klasy Collision utworzony na zajęcia
         "Obliczeniowa fizyka gier".
  \details Klasa przechowuje dane dotyczące zderzenia dwóch obiektów,
  które mogą być potem wykorzystane do rozwiązania zderzenia. Rozwiązanie
  może polegać na znalezieniu położenia i prędkości tych obiektów po zderzeniu.
  Oczywiście dane o kolizji mogą byż wykorzystane do innych celów.
  \author Tomasz Karpiuk
  \date 12-12-2018
  \copyright GNU Public License.
*/

#ifndef COLLISION_H
#define COLLISION_H

#include "CollisionStructs.h"
#include "Collider.h"
#include "../../../thirdparty/glm/glm.hpp"
#include <vector>

class Collision
{
  private:
    //! lista kontaktów pomiędzy dwoma obiektami
    std::vector<Contact*> contacts;
    /*! lista zawierająca dwa wskaźniki do obiektów zderzeniowych
        biorących udział w zderzeniu */
    Collider* colliders[2];
  public:
    //! Konstruktor
    Collision();
    //! Destruktor
    ~Collision();
    //! Dodaje kontakt
    void AddContact(
		  Contact* contact_ //!< wskaźnik do kontaktu, który ma być dodany
		);
    //! Zwraca liczbę kontaktów
    size_t GetContactNumber();
    //! Zwraca wskaźnik do kontaktu o numerze cn_
    Contact* GetContact(
		    size_t cn_ //!< numer kontaktu, który ma być zwrócony
		);
    //! Dodaje wskaźnik do obiektu zderzeniowego
    void AddCollider(
		    Collider* collider_, //!< wskaźnik do obiektu zderzeniowego
		    size_t cn_ //!< numer komponentu zderzeniowego: 0 lub 1
		);
    //! Zwraca wskaźnik do komponentu zderzeniowego o numerze cn_
    Collider* GetCollider(
		    size_t cn_ //!< numer komponentu zderzeniowego: 0 lub 1
		);

};

#endif
