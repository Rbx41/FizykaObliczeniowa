/*
  Utworzono 06-10-2020 na zajęcia z obliczeniowej fizyki gier.
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Interfejs klasy GameObject.
*/

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "Component.h"
#include <vector>

using ComponentVector = std::vector<Component*>;
using VectorIterator = ComponentVector::iterator;

class GameObject : public Object
{
 public:
  GameObject();
  ~GameObject();

  virtual void Update(float dt_);
  virtual void UserUpdate(float dt_);
  void AddComponent(Component* component_);
  void RemoveComponent(Component* component_);
  void RemoveAllComponents();
  void RemoveAllComponents(ComponentType type_);
  int GetId() const;

  template<typename T>
    void GetComponent(ComponentType type_, T*& component_);
  template<typename T>
    void GetAllComponents(ComponentType type_,
      std::vector<T*>& components_);

 private:
  int id;
  ComponentVector components;
  static int objectIdCount;
};

template<typename T>
void GameObject::GetComponent(ComponentType type_, T*& component_)
{
  std::size_t _size = components.size();
  for( std::size_t i = 0; i < _size; ++i ){
    if( components[i]->GetType() == type_ ){
      component_ = static_cast<T*>(components[i]);
      return;
    }
  }
  component_ = nullptr;
}

template<typename T>
void GameObject::GetAllComponents(ComponentType type_,
  std::vector<T*>& components_)
{
  std::size_t _size = components.size();
  for( std::size_t i = 0; i < _size; ++i ){
    if( components[i]->GetType() == type_ ){
      components_.push_back(static_cast<T*>(components[i]));
    }
  }
}

#endif
