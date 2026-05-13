#include "CameraManipulator.h"
#include "core/graphics/RenderEngine.h"

CameraManipulator::CameraManipulator(
  float ex_, float ey_, float ez_,
  float px_, float py_, float pz_,
  float vx_, float vy_, float vz_,
  unsigned int left_,
  unsigned int right_,
  unsigned int forward_,
  unsigned int backward_,
  unsigned int up_,
  unsigned int down_
) :
  ex(ex_), ey(ey_), ez(ez_),
  px(px_), py(py_), pz(pz_),
  vx(vx_), vy(vy_), vz(vz_),
  left(left_), right(right_),
  forward(forward_), backward(backward_),
  up(up_), down(down_)
{
  Application::RegisterGameObject(this);
  view = RenderEngine::GetView();

  view->camera->eyePos = glm::vec3(ex, ey, ez);
  view->camera->lookAt = glm::vec3(px, py, pz);
  view->camera->vel = glm::vec3(vx, vy, vz);
  view->camera->Update();
}

void CameraManipulator::UserUpdate(float dt_)
{
  int mouseX, mouseY;
  if( SDL_GetRelativeMouseState(&mouseX, &mouseY)){
    //std::cout << "Right mouse button pressed\n";
    //std::cout << "Mouse position: (" << mouseX << "," << mouseY << ")\n";
    view->camera->UpdatePitchYaw(mouseX,mouseY);
  }

  if( Application::currKeyStates[ forward ] )
    view->camera->MoveForward(dt_);
  if( Application::currKeyStates[ backward ] )
    view->camera->MoveBackward(dt_);
  if( Application::currKeyStates[ left ] )
    view->camera->MoveLeft(dt_);
  if( Application::currKeyStates[ right ] )
    view->camera->MoveRight(dt_);
  if( Application::currKeyStates[ up ] )
    view->camera->MovePY(dt_);
  if( Application::currKeyStates[ down ] )
    view->camera->MoveNY(dt_);
}
