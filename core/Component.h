/*
  Utworzono 05-10-2020 na zajęcia z obliczeniowej fizyki gier
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Interfejs klasy Component.
*/

#ifndef COMPONENT_H
#define COMPONENT_H

#include "ComponentType.h"
#include "Object.h"

class GameObject;

class Component : public Object
{
 public:
  Component(ComponentType type_);
  virtual ~Component();
  void SetGameObject(GameObject* gameObject_);
  GameObject* GetGameObject() const;
  int GetId() const;
  ComponentType GetType() const;

 protected:
  GameObject* gameObject;

 private:
  int id;
  ComponentType type;
  static int comIdCount;
};

#endif
