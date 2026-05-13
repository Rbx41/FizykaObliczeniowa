#ifndef MY_RIGID_BOX_H
#define MY_RIGID_BOX_H

#include "core/GameObject.h"
#include "../thirdparty/glm/glm.hpp"
#include "core/graphics/Materials.h"

class  MyRigidRect : public GameObject
{
public:
    MyRigidRect(glm::vec2 position_ = {0.f, 2.f}, glm::vec2 velocity_ = {0.f, 0.f} ,  int material_ = UniformMaterial::COPPER, glm::vec2 scale_ = {1.f, 1.f} );
    virtual void UserUpdate(float dt_);
private:
    glm::vec2 position;
    glm::vec2 scale;
    glm::vec2 velocity;
    int material;
};

#endif
