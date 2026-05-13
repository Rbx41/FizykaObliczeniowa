#include "Materials.h"
#include "Image.h"

UniformMaterial::UniformMaterial(MaterialType materialType)
{
  switch(materialType){
  case GREEN_RUBBER:
    diffuse = glm::vec3(0.4f, 0.5f, 0.4f);
    shininess = 0.078125f * 128.f;
    ambient = glm::vec3(0.0f, 0.05f, 0.0f);
    specular = glm::vec3(0.04f, 0.7f, 0.04f);
    break;
  case COPPER:
    diffuse = glm::vec3(0.7038f, 0.27048, 0.0828f);
    shininess = 0.1f * 128.f;
    ambient = glm::vec3(0.19125f, 0.0735f, 0.0225f);
    specular = glm::vec3(0.256777f, 0.137622f, 0.086014f);
    break;
  case GOLD:
    diffuse = glm::vec3(0.75164f, 0.60648f, 0.22648f);
    shininess = 0.4f * 128.f;
    ambient = glm::vec3(0.24725f,	0.1995f, 0.0745f);
    specular = glm::vec3(0.628281f, 0.555802f, 0.366065f);
    break;
  case EMERALD:
    diffuse = glm::vec3(0.07568f, 0.61424f, 0.07568f);
    shininess = 0.6f * 128.f;
    ambient = glm::vec3(0.0215f, 0.1745f, 0.0215f);
    specular = glm::vec3(0.633f, 0.727811f, 0.633f);
    break;
  case JADE:
    ambient = glm::vec3(0.135, 0.2225, 0.1575);
    diffuse = glm::vec3(0.54, 0.89, 0.63);
    specular = glm::vec3(0.316228, 0.316228, 0.316228);
    shininess = 0.1f * 128.f;
    break;
  case OBSIDIAN:
    ambient = glm::vec3(0.05375, 0.05, 0.06625);
    diffuse = glm::vec3(0.18275, 0.17, 0.22525);
    specular = glm::vec3(0.332741, 0.328634, 0.346435);
    shininess = 0.3f * 128.f;
    break;
  case PEARL:
    ambient = glm::vec3(0.25, 0.20725, 0.20725);
    diffuse = glm::vec3(1., 0.829, 0.829);
    specular = glm::vec3(0.296648, 0.296648, 0.296648);
    shininess = 0.088f * 128.f;
    break;
  case RUBY:
    ambient = glm::vec3(0.1745, 0.01175, 0.01175);
    diffuse = glm::vec3(0.61424, 0.04136, 0.04136);
    specular = glm::vec3(0.727811, 0.626959, 0.626959);
    shininess = 0.6f * 128.f;
    break;
  case TURQUOISE:
    ambient = glm::vec3(0.1, 0.18725, 0.1745);
    diffuse = glm::vec3(0.396, 0.74151, 0.69102);
    specular = glm::vec3(0.297254, 0.30829, 0.306678);
    shininess = 0.1f * 128.f;
    break;
  case BRASS:
    ambient = glm::vec3(0.329412, 0.223529, 0.027451);
    diffuse = glm::vec3(0.780392, 0.568627, 0.113725);
    specular = glm::vec3(0.992157, 0.941176, 0.807843);
    shininess = 0.21794872 * 128.f;
    break;
  case BRONZE:
    ambient = glm::vec3(0.2125, 0.1275, 0.054);
    diffuse = glm::vec3(0.714, 0.4284, 0.18144);
    specular = glm::vec3(0.393548, 0.271906, 0.166721);
    shininess = 0.2 * 128.f;
    break;
  case CHROME:
    ambient = glm::vec3(0.25, 0.25, 0.25);
    diffuse = glm::vec3(0.4, 0.4, 0.4);
    specular = glm::vec3(0.774597, 0.774597, 0.774597);
    shininess = 0.6 * 128.f;
    break;
  case SILVER:
    ambient = glm::vec3(0.19225, 0.19225, 0.19225);
    diffuse = glm::vec3(0.50754, 0.50754, 0.50754);
    specular = glm::vec3(0.508273, 0.508273, 0.508273);
    shininess = 0.4 * 128.f;
    break;
  case BLACK_PLASTIC:
    ambient = glm::vec3(0.0, 0.0, 0.0);
    diffuse = glm::vec3(0.01, 0.01, 0.01);
    specular = glm::vec3(0.50, 0.50, 0.50);
    shininess = 0.25 * 128.f;
    break;
  case CYAN_PLASTIC:
    ambient = glm::vec3(0.0, 0.1, 0.06);
    diffuse = glm::vec3(0.0, 0.50980392, 0.50980392);
    specular = glm::vec3(0.50196078, 0.50196078, 0.50196078);
    shininess = 0.25 * 128.f;
    break;
  default:
    ambient = glm::vec3(0.05, 0.05, 0.05);
    diffuse = glm::vec3(0.5, 0.5, 0.5);
    specular = glm::vec3(0.7, 0.7, 0.7);
    shininess = 0.078125f * 128.f;
    break;
  }
}


TextureMaterial::TextureMaterial(
    const char *difName,
    float shi,
    const char *speName,
    const char *ambName
  ) : shininess(shi)
{
  diffuse = 0;
  specular = 0;
  ambient = 0;

  Image *tex2d = new Image(difName);

  glGenTextures(1,&diffuse);
  glBindTexture(GL_TEXTURE_2D, diffuse);
  glTexImage2D(
    GL_TEXTURE_2D,0,GL_RGBA,tex2d->w,tex2d->h,0,
    GL_BGRA,GL_UNSIGNED_BYTE,tex2d->tex
  );
  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(
    GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
    GL_LINEAR_MIPMAP_LINEAR
  );

  if( speName == nullptr ){
    glGenTextures(1,&specular);
    glBindTexture(GL_TEXTURE_2D, specular);
    glTexImage2D(
      GL_TEXTURE_2D,0,GL_RGBA,tex2d->w,tex2d->h,0,
      GL_BGRA,GL_UNSIGNED_BYTE,tex2d->tex
    );
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(
      GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
      GL_LINEAR_MIPMAP_LINEAR
    );
  }

  if( ambName == nullptr ){
    glGenTextures(1,&ambient);
    glBindTexture(GL_TEXTURE_2D, ambient);
    glTexImage2D(
      GL_TEXTURE_2D,0,GL_RGBA,tex2d->w,tex2d->h,0,
      GL_BGRA,GL_UNSIGNED_BYTE,tex2d->tex
    );
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(
      GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
      GL_LINEAR_MIPMAP_LINEAR
    );
  }

  delete tex2d;

  if( speName != nullptr ){
    tex2d = new Image(speName);
    glGenTextures(1,&specular);
    glBindTexture(GL_TEXTURE_2D, specular);
    glTexImage2D(
      GL_TEXTURE_2D,0,GL_RGBA,tex2d->w,tex2d->h,0,
      GL_BGRA,GL_UNSIGNED_BYTE,tex2d->tex
    );
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(
      GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
      GL_LINEAR_MIPMAP_LINEAR
    );
    delete tex2d;
  }

  if( ambName != nullptr ){
    tex2d = new Image(ambName);
    glGenTextures(1,&ambient);
    glBindTexture(GL_TEXTURE_2D, ambient);
    glTexImage2D(
      GL_TEXTURE_2D,0,GL_RGBA,tex2d->w,tex2d->h,0,
      GL_BGRA,GL_UNSIGNED_BYTE,tex2d->tex
    );
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(
      GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
      GL_LINEAR_MIPMAP_LINEAR
    );
    delete tex2d;
  }
}

TextureMaterial::~TextureMaterial()
{
  if(diffuse)
    glDeleteTextures(1,&diffuse);
  if(specular)
    glDeleteTextures(1,&specular);
  if(ambient)
    glDeleteTextures(1,&ambient);
}

void
TextureMaterial::SetMaterial(Shader* shader)
{
  shader->SetScalar1("material.ambient", 0);
  shader->SetScalar1("material.diffuse", 1);
  shader->SetScalar1("material.specular", 2);
  shader->SetScalar1("material.shininess", shininess);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, ambient);
  glActiveTexture(GL_TEXTURE1);
  glBindTexture(GL_TEXTURE_2D, diffuse);
  glActiveTexture(GL_TEXTURE2);
  glBindTexture(GL_TEXTURE_2D, specular);
}
