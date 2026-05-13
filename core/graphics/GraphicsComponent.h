/*
  Utworzono 05-10-2020 na zajęcia z obliczeniowej fizyki gier
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Interfejs klasy GraphicsComponent.
  Jest to bazowy składnik podsystemu graficznego.
  Każdy obiekt, który ma być widoczny na ekranie musi
  zawierać ten składnik.
*/

#ifndef GRAPHICS_COMPONENT_H
#define GRAPHICS_COMPONENT_H

#include "../Component.h"
#include "GraphicsComponentType.h"
#include "Graphical.h"

enum DrawSpace {
  DS_WORLD,
  DS_HUD
};

enum Visibility {
  VS_VISIBLE,
  VS_INVISIBLE
};

class GraphicsComponent : public Component
{
 public:
  GraphicsComponent(
    GraphicsComponentType graphicsComponentType_ = GCT_WORLD_MODEL,
	  Visibility visibility_ = VS_VISIBLE,
	  DrawSpace drawSpace_ = DS_WORLD
	  );
  virtual ~GraphicsComponent();
  GraphicsComponentType GetGraphicsComponentType() const;
  void SetDrawSpace(DrawSpace drawSpace_);
  DrawSpace GetDrawSpace() const;
  void SetVisibility(Visibility visibility_);
  Visibility GetVisibility() const;
  void SetGraphical(Graphical* praphical_);
  Graphical* GetGraphical() const;

 private:
  GraphicsComponentType graphicsComponentType;
  DrawSpace drawSpace;
  Visibility visibility;
  Graphical* graphical;
};

#endif
