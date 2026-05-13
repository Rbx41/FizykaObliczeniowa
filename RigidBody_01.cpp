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
#include "MyRigidBox_01.h"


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
  new MyRigidBox;
}
