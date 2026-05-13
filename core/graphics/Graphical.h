#ifndef GRAPHICAL_H
#define GRAPHICAL_H

#include "GraphicalType.h"
#include "../../../thirdparty/glm/glm.hpp"
#include "Shader.h"

class Graphical
{
protected:
  GraphicalType graphicaType;
public:
  Graphical() {}
  Graphical(GraphicalType type_) : graphicaType(type_) {}
  virtual ~Graphical() {}
  GraphicalType GetType() const { return graphicaType; }
  void SetType(GraphicalType type_) { graphicaType = type_; }
  virtual void SetLocalTransform(const glm::mat4& localTransform_) = 0;
  virtual const glm::mat4& GetLocalTransform() const = 0;
  virtual void SetGlobalTransform(const glm::mat4& localTransform_) = 0;
  virtual const glm::mat4& GetGlobalTransform() const = 0;
  virtual void Draw(Shader* shader_) {};
};

#endif