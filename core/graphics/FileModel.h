/*
  Utworzono 03-06-2020 na zajecia "Programowanie grafiki 3D"
  przez Tomasz Karpiuk.
*/
#ifndef FILE_MODEL_H
#define FILE_MODEL_H

#include "Model.h"
#include <string>

class FileModel : public Model
{
public:
  FileModel(
    std::string modelPath_,
    int type_,
	  float r_ = 0.7f, float g_ = 0.7f, float b_ = 0.7f
  );
  FileModel(
    std::string modelPath_,
	  Material *material_
  );
  ~FileModel();
protected:
  void Create();
private:
  std::string modelPath;
  float r, g, b;
};

#endif
