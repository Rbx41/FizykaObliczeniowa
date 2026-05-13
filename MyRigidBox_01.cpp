#include "Platform_01.h"

#include "MyRigidBox_01.h"
#include "core/Application.h"
#include "core/transform/TransformComponent.h"
// graphics
#include "core/graphics/RenderEngine.h"
#include "core/graphics/GraphicsComponent.h"
#include "core/graphics/FileModel.h"
// physics
#include "core/physics/PhysicsComponent.h"
#include "core/physics/PhysicsEngine.h"
#include "core/physics/Physical.h"
#include "core/physics/RigidBody.h"
// collision
#include "core/collision/CollisionEngine.h"
#include "core/collision/AABBCollider.h"


MyRigidBox::MyRigidBox()
{
    Application::RegisterGameObject(this);
    // Box from file
    // Transform component

    TransformComponent *trnCom = new TransformComponent(
        glm::vec3(0.f, 2.f, 0.f)
    );
    this->AddComponent(trnCom);
    // Graphics component
    GraphicsComponent *grpCom = new GraphicsComponent;
    // Graphics component
    Material *copper = new UniformMaterial(
        UniformMaterial::COPPER
    );
    FileModel* fModel = new FileModel(
        "../models/box.blend",
        copper
    );
    grpCom->SetGraphical(fModel);
    RenderEngine::RegisterComponent(grpCom);
    this->AddComponent(grpCom);
    //Physics component
    PhysicsComponent* phyCom = 
        new PhysicsComponent(PCT_RIGID_BODY);
    Physical* phy = new RigidBody(
        1., // mass
        glm::mat3(1.f), // inertia tensor
        {0.f, 2.f, 0.f}, // initial position
        {1.f, 0.f, 0.f, 0.f}, // initial orientation
        {0.0f, 0.f, 0.f}, // initial velocity
        {1.f, 2.f, 3.f} // initial angular velocity
    );
    phyCom->SetPhysical(phy);
    PhysicsEngine::RegisterComponent(phyCom);
    this->AddComponent(phyCom);

};

void MyRigidBox::UserUpdate(float dt_)
{
    
}