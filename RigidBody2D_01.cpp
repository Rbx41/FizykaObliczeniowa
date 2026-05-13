/*
  Utworzono 11-10-2020 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Przykładowa aplikacja korzystająca z naszego silnika gier.
*/

#include "core/Application.h"
#include "core/graphics/RenderEngine.h"
#include <iostream>
#include "Player_05.h"
#include "Platform_01.h"
#include "CameraManipulator.h"
#include "Wall_03.h"
#include "MyRigidRect_01.h"
#include "core/graphics/GraphicsComponent.h"
#include "GravityField.h"
#include "Floor2D.h"

void InitData();

int main()
{
  /*
     In the future we may read some data from init file
     before Application::Init()
  */

  if( ! Application::Init() ){
    std::cout << "Unable to initialize game!\n";
  } else {
    RenderEngine::InitData();

    InitData();

    Application::Run();
    Application::Close();
  }

  return 0;
}

void InitData()
{
  new CameraManipulator;
  new Wall;
  new Floor2D({0.f,0.f});
  new Floor2D({0.f,6.f});
  // new Floor2D({0.f,7.f});

  new GravityField;
  new MyRigidRect({0.f, 2.f},{6.f, 4.f}, UniformMaterial::COPPER);
  new MyRigidRect({3.f, 2.f},{3.f, 0.f}, UniformMaterial::COPPER);

  new MyRigidRect({-6.f, 8.f},{1.f, 0.f}, UniformMaterial::COPPER);
  new MyRigidRect({3.f, 8.f},{-1.f, 0.f}, UniformMaterial::COPPER);


  //new MyRigidRect({6.f, 6.f},{-1.f, 0.f}, UniformMaterial::EMERALD);
}
