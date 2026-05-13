#include "Platform_01.h"

#include "Floor2D.h"
#include "core/Application.h"
#include "core/transform/TransformComponent.h"
// graphics
#include "core/graphics/RenderEngine.h"
#include "core/graphics/FileModel.h"
#include "core/graphics/GraphicsComponent.h"
// physics
#include "core/physics/PhysicsComponent.h"
#include "core/physics/PhysicsEngine.h"
#include "core/physics/Physical.h"
#include "core/physics/StaticBody2D.h"
// collision
#include "core/collision/CollisionEngine.h"
#include "core/collision/AABBCollider.h"


Floor2D::Floor2D(glm::vec2 position_,glm::vec2 velocity_, int material_ ,glm::vec2 scale_ )
{
    position = position_;
    scale = scale_;
    velocity = velocity_;
    material = material_;

    Application::RegisterGameObject(this);
    // Box from file
    // Transform component

    TransformComponent *trnCom = new TransformComponent(
        glm::vec3(position.x, position.y, 0.f), glm::vec3(scale.x, scale.y, 0.01f)
    );
    this->AddComponent(trnCom);
    // Graphics component
    GraphicsComponent *grpCom = new GraphicsComponent;
    // Graphics component
    Material *copper = new UniformMaterial(
        material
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
        new PhysicsComponent(PCT_STATIC_BODY2D);
    Physical* phy = new StaticBody2D(
        {position.x, position.y} // initial position
    );
    phyCom->SetPhysical(phy);
    
    PhysicsEngine::RegisterComponent(phyCom);
    this->AddComponent(phyCom);

        // Collision component
    CollisionComponent* colCom =
    new CollisionComponent(CCT_AABB);
    Collider* col = new AABBCollider(
        {position.x, position.y, 0.0f}, // position
        scale.x, scale.y, 0.01f // radi
    );

    colCom->SetCollider(col);
    CollisionEngine::RegisterComponent(colCom);
    this->AddComponent(colCom);

};

void Floor2D::UserUpdate(float dt_)
{
    
}