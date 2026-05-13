#include "Player_07.h"

Player::Player(
  float x_, float y_, float z_,
  float vx_, float vy_, float vz_,
  float r_,
  unsigned int left_,
  unsigned int right_,
  unsigned int jump_
)
  : left(left_), right(right_), jump(jump_)
{
  Application::RegisterGameObject(this);
  
  // Transform component
  transform = new TransformComponent(
    glm::vec3(x_, y_, z_),
    glm::vec3(r_, r_, r_)
  );
  this->AddComponent(transform);
  
  // Graphics component
  Material *copper = new UniformMaterial(UniformMaterial::COPPER);
  GraphicsComponent *grpCom = new GraphicsComponent;
  FileModel* fModel = new FileModel(
    "../models/ball.obj",
    copper
  );
  glm::mat4 mat = glm::mat4(1.f);
  mat = glm::translate(mat, {0.f, 0.f, 0.f});
  mat = glm::rotate(mat, 0.f, {0.f, -1.f, 0.f});
  mat = glm::scale(mat, {1.f, 1.f, 1.f});
  fModel->SetLocalTransform(mat);
  grpCom->SetGraphical(fModel);
  RenderEngine::RegisterComponent(grpCom);
  this->AddComponent(grpCom);
  
  //Physics component
  PhysicsComponent* phyCom =
    new PhysicsComponent(PCT_PARTICLE);
  particle = new Particle(
    r_ * r_ * r_, // mass
    {x_, y_, z_}, // initial position
    {vx_, vy_, vz_}, // initial velocity
    0.5f // restitution
  );
  phyCom->SetPhysical(particle);
  PhysicsEngine::RegisterComponent(phyCom);
  this->AddComponent(phyCom);

  // Collision component
  CollisionComponent* colCom =
    new CollisionComponent(CCT_SPHERE);
  Collider* col = new SphereCollider(
    {x_, y_, z_}, // positions
    r_ // radius
  );
  colCom->SetCollider(col);
  CollisionEngine::RegisterComponent(colCom);
  this->AddComponent(colCom);

  // Particle emitter
  emitter = new PSEmitter(glm::vec3(0.f,2.f,0.f));
  emitter->SetEmitRate(20);
  PSGenerator* generator =
    new PSPointGenerator;
  emitter->AddGenerator(generator);
  generator = new PSUniformGenerator(true, 10., 10.);
  emitter->AddGenerator(generator);
  generator = new PSRandomVelocityGenerator(
    glm::vec3(-1.f, 5.f, -1.f),
    glm::vec3(1.f, 10.f, 1.f)
  );
  emitter->AddGenerator(generator);

  generator = new PSRandomScaleGenerator(
    glm::vec3(0.02f, 0.02f, 0.02f),
    glm::vec3(0.15f, 0.15f, 0.15f)
  );
  emitter->AddGenerator(generator);

  PSForce* force = new PSConstantForce(
    {0.f, 0.f, 0.f},
    1000.f,
    {0.5f, 0.f, 0.f}
  );

  emitter->AddForce(force);
  emitter->ApplyForces();

  phyCom = new PhysicsComponent(PCT_PARTICLE_EMITTER);
  phyCom->SetPhysical(emitter);
  PhysicsEngine::RegisterComponent(phyCom);
  this->AddComponent(phyCom);

  // Particle emitter graphics component
  grpCom = new GraphicsComponent(
    GCT_WORLD_PARTICLE_EMITTER_MODEL
  );
  Box *box = new Box(1.f, 1.f, 1.f);
  ParticleEmitterModel *peModel =
    new ParticleEmitterModel(box, emitter);
  grpCom->SetGraphical(peModel);
  RenderEngine::RegisterComponent(grpCom);
  this->AddComponent(grpCom);

  view = RenderEngine::GetView();
  glm::vec3 position = transform->GetPosition();
  view->camera->eyePos = position + glm::vec3(0.f, 2.f, 10.f);
  view->camera->lookAt = position;
  view->camera->Update();
}

void Player::UserUpdate(float dt_)
{
  if( Application::currKeyStates[ right ] )
    particle->AddAcceleration(glm::vec3(10.f, 0.f, 0.f));
  if( Application::currKeyStates[ left ] )
    particle->AddAcceleration(glm::vec3(-10.f, 0.f, 0.f));
  if( Application::currKeyStates[ jump ] ){
    particle->AddAcceleration(glm::vec3(0.f, 30.f, 0.f));
    //std::cout << "Player jumps ..." << std::endl;
  }

  glm::vec3 position = transform->GetPosition();
  view->camera->eyePos = position + glm::vec3(0.f, 2.f, 10.f);
  view->camera->lookAt = position;
  view->camera->Update();
}
