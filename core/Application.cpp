/*
  Utworzono 04-10-2020 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Implementacja klasy Application. Obiekt odpowiadający za główne
  okno aplikacji.
*/

#include "Application.h"
#include "graphics/RenderEngine.h"
#include "physics/PhysicsEngine.h"
#include "collision/CollisionEngine.h"

const unsigned char* Application::currKeyStates = nullptr;
double Application::fpsTimerSpan = 1.;

namespace {

  bool quit = false;
  bool lShift = false;
  bool timePaused = false;// pause time
  bool wireDraw = false;// draw wireframe

  using GameObjects = std::vector<GameObject*>;
  GameObjects gameObjects;

}

bool Application::Init()
{
  bool success = true;
  // Initialize SDL
  if( SDL_Init( SDL_INIT_VIDEO ) < 0 ){
    std::cout << "SDL could not initialize! SDL Error: "
	      << SDL_GetError() << std::endl;
    success = false;
  } else {
    success = RenderEngine::Init();
  }
  return success;
}

void Application::Close()
{
  RenderEngine::Close();
  // Quit SDL subsystems
  SDL_Quit();
}


void Application::Update(double dt_){
  Application::currKeyStates = SDL_GetKeyboardState( NULL );

  // Update all game objects
  for( size_t i = 0; i < gameObjects.size(); ++i )
    gameObjects[i]->Update((float)dt_);

  // Update all subsystems
  CollisionEngine::Update(dt_);
  PhysicsEngine::Update(dt_);
  RenderEngine::Update(dt_);
}


void
Application::PollEvents(){
  SDL_Event e;
  // Handle events on queue one by one
  while( SDL_PollEvent( &e ) ){
    switch( e.type ){
    case SDL_QUIT:// Application requests quit
      quit = true;
      break;
    case SDL_WINDOWEVENT:// Window state change
      switch(e.window.event){
      case SDL_WINDOWEVENT_RESIZED:
	      RenderEngine::UpdateView(e);
	      break;
      }
      break;
    case SDL_KEYDOWN:
      switch( e.key.keysym.sym ){
      case SDLK_ESCAPE:// Escape terminates game
	      quit = true;
	      break;
      case SDLK_LSHIFT:
	      lShift = true;
	      break;
      case SDLK_v:
	      if( lShift == true ){
	        if( SDL_GL_SetSwapInterval( 0 ) < 0 ){
	          std::cout << "Warning: Unable to switch off VSync! SDL Error: "
		          << SDL_GetError() << std::endl;
	        } else {
	          std::cout << "VSync off" << std::endl;
	        }
	      } else {
	        if( SDL_GL_SetSwapInterval( 1 ) < 0 ){
	           std::cout << "Warning: Unable to switch on VSync! SDL Error: "
		           << SDL_GetError() << std::endl;
	        } else {
	          std::cout << "VSync on" << std::endl;
	        }
	      }
	      break;
      case SDLK_p:
  	    if( !timePaused ){
          timePaused = true;
  	      std::cout << "Pause ON" << std::endl;
  	    } else {
          timePaused = false;
  	      std::cout << "Pause OFF" << std::endl;
  	    }
  	    break;
      case SDLK_l:
    	  if( !wireDraw ){
          glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
          wireDraw = true;
    	    std::cout << "Wireframe" << std::endl;
    	  } else {
          glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
          wireDraw = false;
    	    std::cout << "Solid" << std::endl;
    	  }
    	  break;
      }// switch( e.key.keysym.sym )
      break;
    case SDL_KEYUP:
      switch( e.key.keysym.sym ){
      case SDLK_LSHIFT:
	    lShift = false;
	    break;
    }
    break;
    } // switch( e.type )
  } // while( SDL_PollEvent( &e ) )
}


void Application::Run(){
  unsigned long hiResFreq = SDL_GetPerformanceFrequency();
  double hiResTick = 1. / hiResFreq;
  unsigned long currentTime = SDL_GetPerformanceCounter();
  unsigned long lastTime = currentTime;
  std::cout << "Hi-resolution tick: " << hiResTick << " sec." << std::endl;
  SDL_Delay( 1 );// Wait 1 milisecond
  /*
    The game loop
  */
  double fpsTimer = 0.;
  while( !quit ){
    // Timing
    currentTime = SDL_GetPerformanceCounter();
    unsigned long elapsedTime = currentTime - lastTime;
    lastTime = currentTime;
    double dt = elapsedTime * hiResTick;
    fpsTimer += dt;
    if( fpsTimer > Application::fpsTimerSpan )
    {
	    fpsTimer -= Application::fpsTimerSpan;
	    double fps = 1. / dt;// Frame per second
	    std::cout << "FPS = " << fps << std::endl;
	  }
    PollEvents();// Event processing
    if( !timePaused ){
      Application::Update((float)dt);// Update game: collisions, physics, AI, etc. ...
    }
    RenderEngine::Draw();// Render scene (frame)
    SDL_GL_SwapWindow( RenderEngine::gameWindow );// Swap buffers
  }// while( !quit )
}


void Application::RegisterGameObject(GameObject* gameObject_)
{
  gameObjects.push_back(gameObject_);
}

void Application::UnregisterGameObject(GameObject* gameObject_)
{
  for( size_t i = 0; i < gameObjects.size(); ++i )
  {
    if( gameObjects[i] == gameObject_ )
    {
      gameObjects[i] = gameObjects[gameObjects.size()-1];
      gameObjects.pop_back();
    }
  }
}