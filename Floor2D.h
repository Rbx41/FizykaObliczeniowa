#ifndef FLOOR2D
#define FLOOR2D

#include "core/GameObject.h"
#include "../thirdparty/glm/glm.hpp"
#include "core/graphics/Materials.h"

class  Floor2D : public GameObject
{
public:
    Floor2D(glm::vec2 position_ = {0.f, 0.f}, glm::vec2 velocity_ = {0.f, 0.f} ,  int material_ = UniformMaterial::COPPER, glm::vec2 scale_ = {20.f, 0.1f} );
    virtual void UserUpdate(float dt_);
private:
    glm::vec2 position;
    glm::vec2 scale;
    glm::vec2 velocity;
    int material;
};

#endif
