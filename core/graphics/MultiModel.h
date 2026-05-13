/*
  Utworzono 07-12-2023 przez Tomasz Karpiuk.
*/
#ifndef MULTI_MODEL_H
#define MULTI_MODEL_H

#include "Transform.h"
#include "Model.h"
#include "Shader.h"
#include "Materials.h"

class MultiModel : public Transform
{
protected:
  Model *model;
  unsigned int nInst;
  size_t *nInstP;
  unsigned int nFloatVbos;
  unsigned int *sFloatVbos;
  float **floatVbos;
  unsigned int nVbos;
  unsigned int *vbos;

public:
  MultiModel(
    Model *model_ = nullptr
	);
  virtual ~MultiModel();
  virtual void Draw(Shader* shader_);
};

#endif
