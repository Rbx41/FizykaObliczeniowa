#include "Collision.h"

/*!
  Konstruktor inicjalizuje tablicę colComs wskaźnikami nullptr.
 */
Collision::Collision()
{
  colliders[0] = nullptr;
  colliders[1] = nullptr;
}

/*!
  Destruktor czyści wektor contacts.
 */
Collision::~Collision()
{
  for( auto contact : contacts )
    delete contact;
  contacts.clear();
}

void
Collision::AddContact(
	Contact* contact_ // wskaźnik do kontaktu, który ma być dodany
)
{
  contacts.push_back(contact_);
}

size_t
Collision::GetContactNumber()
{
  return contacts.size();
}

Contact*
Collision::GetContact(
	size_t cn_ // numer kontaktu, który ma być zwrócony
)
{
  return contacts[cn_];
}

void
Collision::AddCollider(
	Collider* collider_, // wskaźnik do obiektu zderzeniowego
  size_t cn_ // numer obiektu zderzeniowego: 0 lub 1
)
{
  assert( cn_ == 0 || cn_ == 1 );
  colliders[cn_] = collider_;
}

Collider*
Collision::GetCollider(
	size_t cn_ // numer obiektu zderzeniowego: 0 lub 1
)
{
  assert( cn_ == 0 || cn_ == 1 );
  return colliders[cn_];
}
