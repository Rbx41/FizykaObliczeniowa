/*
  Utworzono 04-10-2020 na zajecia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Interfejs klasy RenderEngine. Silnik graficzny będący
  składnikiem silnika gry.
*/

#ifndef RENDER_ENGINE_H
#define RENDER_ENGINE_H

#include <GL/glew.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <GL/glu.h>
#include <iostream>
#include <string>
#include "GraphicsComponent.h"
#include "View.h"

enum EnvType {
  ET_User,
  ET_OneDirLight
};

class RenderEngine {
 public:
  static bool Init();// Starts up SDL, creates window, and initializes OpenGL
  static bool InitGL();// OpenGL initialization
  static void UpdateView(SDL_Event &);// Update view
  static void InitData(EnvType envType_ = ET_OneDirLight);// Init data
  static void Update(double);// Update game
  static void Draw();// Render scene
  static void Close();// Shuts down SDL and OpenGL

  static SDL_Window* gameWindow;// The window we'll be rendering to

  static void RegisterComponent(GraphicsComponent* component_);
  static void UnregisterComponent(GraphicsComponent* component_);
  static View* GetView();// Returns pointer to view.
                         // Allows to control camera outside RenderEngine
};

#endif
