/*
  Utworzono 06-10-2020 na zajęcia z obliczeniowej fizyki gier.
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Implementacja klasy GameObject.
*/

#include "GameObject.h"
#include <algorithm>
#include <iostream>


int GameObject::objectIdCount = 0;


GameObject::GameObject()
  : id(++objectIdCount),
    components()
{}


GameObject::~GameObject()
{
  RemoveAllComponents();
}


void GameObject::Update(float dt_)
{
  UserUpdate(dt_);

  for( size_t i = 0; i < components.size(); ++i ){
    components[i]->Update(dt_);
  }
}


void GameObject::UserUpdate(float dt_)
{}


void GameObject::AddComponent(Component* component_)
{
  VectorIterator end = components.end();
  VectorIterator element = std::find(components.begin(), end, component_);
  if( element != end ) return;

  component_->SetGameObject(this);
  components.push_back(component_);
}


void GameObject::RemoveComponent(Component* component_)
{
  VectorIterator end = components.end();
  VectorIterator element = std::find(components.begin(), end, component_);
  if( element == end ) return;

  std::iter_swap(element, --end);
  components.pop_back();

  component_->SetGameObject(nullptr);
  delete component_;
}


void GameObject::RemoveAllComponents()
{
  for( size_t i = 0; i < components.size(); ++i )
    delete components[i];
  components.clear();
}


void GameObject::RemoveAllComponents(ComponentType type_)
{
  for( size_t i = 0; i < components.size(); ++i ){
    if( components[i]->GetType() == type_ ){
      delete components[i];
      components[i] = components[components.size()-1];
      components.pop_back();
      --i;
    }
  }
}


int GameObject::GetId() const
{
  return id;
}
