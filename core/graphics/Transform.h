#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "../../../thirdparty/glm/glm.hpp"
#include "Graphical.h"

class Transform : public Graphical
{
public:
  glm::mat4 localTransform;
  glm::mat4 globalTransform;
protected:
  glm::mat4 modelTransform;

public:
  Transform(
    const glm::mat4& localTransform_ = glm::mat4(1.f),
    const glm::mat4& globalTransform_ = glm::mat4(1.f)
  );
  void SetLocalTransform(const glm::mat4& localTransform_);
  const glm::mat4& GetLocalTransform() const;
  void SetGlobalTransform(const glm::mat4& globalTransform_);
  const glm::mat4& GetGlobalTransform() const;
};

#endif