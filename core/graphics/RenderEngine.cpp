/*
  Utworzono 04-10-2020 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Implementacja klasy RenderEngine. Silnik graficzny będący
  składnikiem silnika gry.
*/

#include "RenderEngine.h"
#include "../Application.h"
#include "View.h"
#include "Shader.h"
#include "Lights.h"
#include <vector>
#include "../transform/TransformComponent.h"
#include "../GameObject.h"

SDL_Window* RenderEngine::gameWindow = NULL;// Handle to app window

namespace 
{
  std::string windowTitle = "Silnik gier";// Window title
  unsigned int maGL = 3;// Major OpenGL version
  unsigned int miGL = 3;// Minor OpenGL version
  unsigned int screenWidth = 1440;// Initial screen width
  unsigned int screenHeight = 900;// Initial screen height
  SDL_GLContext glContext = NULL;// Handle to OpenGL context

  View* view = nullptr;// View object containing camera
  Shader* shader = nullptr;// Shader object
  Shader* peShader = nullptr;// Shader object for particle emitters
  AmbientLight *ambientLight = nullptr;// Ambient scene light
  DirectionalLight *directionalLight = nullptr;// Directional light

  using GraphicsComponents = std::vector<GraphicsComponent*>;
  GraphicsComponents worldModelComponents;
  GraphicsComponents worldLightComponents;
  GraphicsComponents worldPEComponents;
}

void
RenderEngine::InitData(EnvType envType_)
{
  glClearColor(0.5,0.5,1.,1.);
  glEnable(GL_DEPTH_TEST);

  view = new View(screenWidth, screenHeight);
  view->camera->eyePos = glm::vec3(0.f, 2.f, 15.f);
  view->camera->lookAt = glm::vec3(0.f, 0.f, 0.f);
  view->camera->vel = glm::vec3(10.f, 10.f, 10.f);
  view->camera->Update();

  if( envType_ != ET_User ){
    switch(envType_){
    case ET_OneDirLight:

      shader = new Shader("../shaders/ViewTransform5.vert",
                          "../shaders/PhongModel5.frag");

      peShader = new Shader("../shaders/ParticleEmitter.vert",
                            "../shaders/ParticleEmitter.frag");

      ambientLight = new AmbientLight();
      glm::vec3 dir = {-1., -1., -1.};
      dir = glm::normalize(dir);
      directionalLight = new DirectionalLight(
        0,
        dir.x, dir.y, dir.z
      );

      return;
    }
  }
}


void
RenderEngine::Draw()
{
  // Clear color buffer
  glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

  // Pass uniforms to shader program
  if( shader != nullptr ){
    shader->Use();
    view->SetView(shader);
    ambientLight->SetLight(shader);
    directionalLight->SetLight(shader);
  }

  //Draw all objects in world space
  for( size_t i = 0; i < worldModelComponents.size(); ++i ){

    GraphicsComponent* grpCom =  worldModelComponents[i];
    GameObject* obj = grpCom->GetGameObject();
    //std::cout << obj << std::endl;
    TransformComponent* trnCom = nullptr;
    obj->GetComponent(CT_TRANSFORM, trnCom);
    //std::cout << trnCom << std::endl;
    if( trnCom )
    {
      grpCom->GetGraphical()->SetGlobalTransform(trnCom->model);
      grpCom->GetGraphical()->Draw(shader);
    }
  }

  if( peShader != nullptr ){
    peShader->Use();
    view->SetView(peShader);
    ambientLight->SetLight(peShader);
    directionalLight->SetLight(peShader);
  }

  //Draw all PE objects in world space
  for( size_t i = 0; i < worldPEComponents.size(); ++i ){
    //std::cout << "Bla" << std::endl;
    GraphicsComponent* grpCom = worldPEComponents[i];
    //GameObject* obj = grpCom->GetGameObject();
    //std::cout << obj << std::endl;
    //TransformComponent* trnCom = nullptr;
    //obj->GetComponent(CT_TRANSFORM, trnCom);
    //if( trnCom )
    //{
      //grpCom->GetModel()->SetLocalTransform(trnCom->model);
    //}
    grpCom->GetGraphical()->Draw(peShader);
  }
}


void
RenderEngine::Update(double dt_)
{
  /*
  int mouseX, mouseY;
  if( SDL_GetRelativeMouseState(&mouseX, &mouseY) &
      SDL_BUTTON(SDL_BUTTON_RIGHT) ){
    view->camera->UpdatePitchYaw(mouseX,mouseY);
  }

  if( Application::currKeyStates[ SDL_SCANCODE_W ] )
    view->camera->MoveForward((float)dt_);
  if( Application::currKeyStates[ SDL_SCANCODE_S ] )
  view->camera->MoveBackward((float)dt_);
  if( Application::currKeyStates[ SDL_SCANCODE_A ] )
    view->camera->MoveLeft((float)dt_);
  if( Application::currKeyStates[ SDL_SCANCODE_D ] )
    view->camera->MoveRight((float)dt_);
  if( Application::currKeyStates[ SDL_SCANCODE_Z ] )
    view->camera->MovePY((float)dt_);
  if( Application::currKeyStates[ SDL_SCANCODE_C ] )
    view->camera->MoveNY((float)dt_);
  */
}


void
RenderEngine::UpdateView(SDL_Event &event)
{
  screenWidth = (unsigned int)event.window.data1;
  screenHeight = (unsigned int)event.window.data2;
  std::cout << "Window resized: " << screenWidth << " x "
	    << screenHeight << std::endl;
  view->SetScreen(screenWidth, screenHeight);
}


bool
RenderEngine::Init()
{
  // Set OpenGL hints
  SDL_GL_SetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, maGL );
  SDL_GL_SetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, miGL );
  // Create window
  gameWindow = SDL_CreateWindow(
    windowTitle.c_str(),
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		screenWidth,
		screenHeight,
		SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
	);
  if( gameWindow == NULL ){
    std::cout << "Window could not be created! SDL Error: "
		  << SDL_GetError() << std::endl;
    return false;
  }
  // Create OpenGL context
  glContext = SDL_GL_CreateContext( gameWindow );
  if( glContext == NULL ){
	  std::cout << "OpenGL context could not be created! SDL Error: "
		  << SDL_GetError() << std::endl;
	   return false;
  }
  //Use Vsync
	if( SDL_GL_SetSwapInterval( 0 ) < 0 )
	{
	  std::cout << "Warning: Unable to set VSync! SDL Error: "
		  << SDL_GetError() << std::endl;
	}
  //Initialize OpenGL
  if( !InitGL() )
	{
	  std::cout << "Unable to initialize OpenGL!\n";
	  return false;
	}

  return true;
}


bool
RenderEngine::InitGL()
{
  GLenum error = GL_NO_ERROR;
  if( maGL <= 2 )
  {
    //Initialize Modelview Matrix
    glMatrixMode( GL_MODELVIEW );
    glLoadIdentity();
    //Check for error
    error = glGetError();
    if( error != GL_NO_ERROR ){
      std::cout << "Error initializing OpenGL! "
	      << gluErrorString( error ) << std::endl;
      return false;
    }
    //Initialize clear color
    glClearColor( 0.3f, 0.3f, 0.3f, 1.f );
    //Check for error
    error = glGetError();
    if( error != GL_NO_ERROR ){
      std::cout << "Error initializing OpenGL! "
	      << gluErrorString( error ) << std::endl;
      return false;
    }
  } else {
    //Initialize clear color
    glClearColor( 0.3f, 0.3f, 1.f, 1.f );
    //Check for error
    error = glGetError();
    if( error != GL_NO_ERROR ){
      std::cout << "Error initializing OpenGL! "
	      << gluErrorString( error ) << std::endl;
      return false;
    }
  }
  // Initialize GLEW
  glewExperimental = true;
  if( glewInit() != GLEW_OK ){
    std::cout << "Failed to initialize GLEW.\n";
    return false;
  }
  std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
  return true;
}


void
RenderEngine::Close()
{
  // Delete OpenGL context
  SDL_GL_DeleteContext( glContext );
  // Destroy window
  SDL_DestroyWindow( gameWindow );
  gameWindow = NULL;
}


void
RenderEngine::RegisterComponent(
  GraphicsComponent* component_ 
) 
{
  switch(component_->GetGraphicsComponentType()){
  case GCT_WORLD_MODEL:
    worldModelComponents.push_back(component_);
    return;
  case GCT_WORLD_LIGHT:
    worldLightComponents.push_back(component_);
    return;
  case GCT_WORLD_PARTICLE_EMITTER_MODEL:
    worldPEComponents.push_back(component_);
    return;
  };
}


void
RenderEngine::UnregisterComponent(
  GraphicsComponent* component_)
{
  switch(component_->GetGraphicsComponentType()){
  case GCT_WORLD_MODEL:
    for( std::size_t i = 0; i < worldModelComponents.size(); ++i ){
      if( worldModelComponents[i] == component_ ){
        worldModelComponents[i] =
          worldModelComponents[worldModelComponents.size()-1];
      worldModelComponents.pop_back();
      }
    }
    return;
  case GCT_WORLD_LIGHT:
    for( size_t i = 0; i < worldLightComponents.size(); ++i ){
      if( worldLightComponents[i] == component_ ){
        worldLightComponents[i] =
          worldLightComponents[worldLightComponents.size()-1];
        worldLightComponents.pop_back();
      }
    }
    return;
  case GCT_WORLD_PARTICLE_EMITTER_MODEL:
    for( size_t i = 0; i < worldPEComponents.size(); ++i ){
      if( worldPEComponents[i] == component_ ){
      worldPEComponents[i] = 
        worldPEComponents[worldPEComponents.size()-1];
      worldPEComponents.pop_back();
    }
  }
  }
}

View*
RenderEngine::GetView()
{
  return view; 
}