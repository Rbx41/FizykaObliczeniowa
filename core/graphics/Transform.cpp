#include "Transform.h"

Transform::Transform(
  const glm::mat4& localTransform_,
  const glm::mat4& globalTransform_
) : 
localTransform(localTransform_),
globalTransform(localTransform_)
{
  modelTransform = globalTransform * localTransform;
}

void
Transform::SetLocalTransform(const glm::mat4& localTransform_)
{
  localTransform = localTransform_;
  modelTransform = globalTransform * localTransform;
}

const glm::mat4&
Transform::GetLocalTransform() const
{
  return localTransform;
}

void
Transform::SetGlobalTransform(const glm::mat4& globalTransform_)
{
  globalTransform = globalTransform_;
  modelTransform = globalTransform * localTransform;
}

const glm::mat4&
Transform::GetGlobalTransform() const
{
  return globalTransform;
}