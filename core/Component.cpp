/*
  Utworzono 05-10-2020 na zajęcia z obliczeniowej fizyki gier
  przez Tomasz Karpiuk.

  Silnik grier na zajęcia.
  Implementacja klasy Component.
*/

#include "Component.h"

int Component::comIdCount = 0;

Component::Component(ComponentType type_)
  : gameObject(nullptr),
    id(++comIdCount),
    type(type_)
{}

Component::~Component()
{}

void Component::SetGameObject(GameObject* gameObject_)
{
  gameObject = gameObject_;
}

GameObject* Component::GetGameObject() const
{
  return gameObject;
}

int Component::GetId() const
{
  return id;
}

ComponentType Component::GetType() const
{
  return type;
}
