#include "GraphicsComponent.h"

GraphicsComponent::GraphicsComponent(
  GraphicsComponentType graphicsComponentType_,
	Visibility visibility_,
	DrawSpace drawSpace_
)
: Component(CT_GRAPHICS),
  graphicsComponentType(graphicsComponentType_),
  drawSpace(drawSpace_),
  visibility(visibility_),
  graphical(nullptr)
{}

GraphicsComponent::~GraphicsComponent()
{}

GraphicsComponentType
GraphicsComponent::GetGraphicsComponentType() const
{
  return graphicsComponentType;
}

void
GraphicsComponent::SetDrawSpace(DrawSpace drawSpace_)
{
  drawSpace = drawSpace_;
}

DrawSpace GraphicsComponent::GetDrawSpace() const
{
  return drawSpace;
}

void
GraphicsComponent::SetVisibility(Visibility visibility_)
{
  visibility = visibility_;
}

Visibility GraphicsComponent::GetVisibility() const
{
  return visibility;
}

void GraphicsComponent::SetGraphical(Graphical* graphical_)
{
  graphical = graphical_;
}

Graphical* GraphicsComponent::GetGraphical() const
{
  return graphical;
}
