/*
  Utworzono 07-12-2023 przez Tomasz Karpiuk.
*/

#include "ParticleEmitterModel.h"

ParticleEmitterModel::ParticleEmitterModel(
  Model *model_,
  PSEmitter *emitter_
) :
  MultiModel(model_),
  emitter(emitter_)
{
  if( model && emitter )
  {
    nInst = emitter->particles->max;
    nInstP = &(emitter->particles->countAlive);
    nFloatVbos = 4;
    sFloatVbos = new unsigned int [nFloatVbos];
    sFloatVbos[0] = 3;
    sFloatVbos[1] = 3;
    sFloatVbos[2] = 3;
    sFloatVbos[3] = 4;
    floatVbos = new float* [nFloatVbos];
    floatVbos[0] = (float*)(emitter->particles->cPosition);
    floatVbos[1] = (float*)(emitter->particles->cScale);
    floatVbos[2] = (float*)(emitter->particles->cColor);
    floatVbos[3] = (float*)(emitter->particles->cOrientation);

    nVbos = nFloatVbos;
    vbos = new unsigned int [nVbos];
    glGenBuffers(nVbos, vbos);

    Mesh** meshes = model->GetMeshes();
    for(int i = 0; i < model->GetNMeshes(); i++)
    {
      glBindVertexArray(meshes[i]->vao);
      for(int j = 0; j < (int)nFloatVbos; j++)
      {
        glBindBuffer(GL_ARRAY_BUFFER, vbos[j]);
        glEnableVertexAttribArray(4+j);
        glVertexAttribPointer(4+j, sFloatVbos[j], GL_FLOAT, GL_FALSE,
			       sFloatVbos[j] * sizeof(float), (void*)0);
        glVertexAttribDivisor(4+j, 1);
      }
      glBindVertexArray(0);
    }
  }
}

ParticleEmitterModel::~ParticleEmitterModel()
{
  if( model && emitter )
  {
    glDeleteBuffers(nVbos, vbos);
    delete [] vbos;
    delete [] floatVbos;
    delete [] sFloatVbos;
  }
}
