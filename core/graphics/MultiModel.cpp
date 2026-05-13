/*
  Utworzono 08-11-2020 przez Tomasz Karpiuk.
*/

#include "MultiModel.h"

MultiModel::MultiModel(
  Model *model_
) :
  model(model_)
{
  nInst = 0;
  nInstP = nullptr;
  nFloatVbos = 0;
  sFloatVbos = nullptr;
  floatVbos = nullptr;
  nVbos = 0;
  vbos = nullptr;
}

MultiModel::~MultiModel()
{}

void
MultiModel::Draw(Shader* shader_)
{
  if( model )
  {
    if( nInstP ) nInst = (unsigned int)(*nInstP);

    for( int i = 0; i < (int)nFloatVbos; i++ )
    {
      glBindBuffer(GL_ARRAY_BUFFER, vbos[i]);
      glBufferData(
        GL_ARRAY_BUFFER,
        nInst * sFloatVbos[i] * sizeof(float),
	      floatVbos[i], GL_DYNAMIC_DRAW
      );
    }

    Mesh** meshes = model->GetMeshes();
    for( int i = 0; i < model->GetNMeshes(); i++ )
    {
      glm::mat4 modelM = modelTransform * meshes[i]->localTransform;
      glUniformMatrix4fv(glGetUniformLocation(shader_->program, "model"),
        1, GL_FALSE, glm::value_ptr(modelM));
      glm::mat3 normalM = glm::mat3(glm::inverse(glm::transpose(modelM)));
      glUniformMatrix3fv(glGetUniformLocation(shader_->program, "normal"),
                     1, GL_FALSE, glm::value_ptr(normalM));
      glBindVertexArray(meshes[i]->vao);
      //std::cout << meshes[i]->nIndices << std::endl;
      //std::cout << nInst << std::endl;
      glDrawElementsInstanced(GL_TRIANGLES, meshes[i]->nIndices,
			    GL_UNSIGNED_INT, 0, nInst);
    }
  }
}
