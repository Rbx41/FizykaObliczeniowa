/*
  Utworzono 03-06-2020 na zajecia "Programowanie grafiki 3D"
  przez Tomasz Karpiuk.
*/

#include "FileModel.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <iostream>

FileModel::FileModel(
  std::string modelPath_,
  int type_,
	float r_, float g_, float b_
) : modelPath(modelPath_),
    r(r_), g(g_), b(b_)
{
  type = type_;
  Create();
  isMaterial = false;
  if( type == MATERIAL ){
    Material *material = new UniformMaterial(
      r, g, b, // diffuse
      128.f,    // shininess
      r, g, b,  // ambient
      0.2f, 0.2f, 0.2f
    );
    materials = new Material* [nMeshes];
    for( int i = 0; i < nMeshes; i++ )
      materials[i] = material;
    isMaterial = true;
  }
}

FileModel::FileModel(
  std::string modelPath_,
  Material *material_
) : modelPath(modelPath_)
{
  type = MATERIAL;
  r = 0.7f;
  g = 0.7f;
  b = 0.7f;
  Create();
  materials = new Material* [nMeshes];
  for( int i = 0; i < nMeshes; i++ )
    materials[i] = material_;
  isMaterial = false;
}

FileModel::~FileModel()
{
  for( int i = 0; i < nMeshes; i++ )
    delete meshes[i];
  delete [] meshes;
}

void
FileModel::Create()
{
  nMeshes = 0;
  meshes = nullptr;

  std::cout << "Loading model from: " << modelPath << std::endl;
  Assimp::Importer importer;
  const aiScene *scene = importer.ReadFile(
    modelPath,
		aiProcess_Triangulate |
		aiProcess_FlipUVs |
		aiProcess_GenNormals |
		aiProcess_SplitLargeMeshes
  );

  if( !scene ||
      !scene->mRootNode ||
      scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE )
  {
    std::cout << "Assimp error: " << importer.GetErrorString() << std::endl;
    exit(0);
  }

  nMeshes = scene->mNumMeshes;
  std::cout << "Number of meshes: " << nMeshes << std::endl;
  meshes = new Mesh* [nMeshes];

  // process all meshes in scene
  for( uint32_t i = 0; i < scene->mNumMeshes; i++ )
  {
    aiMesh *mesh = scene->mMeshes[i];
    // process mesh
    std::cout << "Mesh: " << i << std::endl;
    int nVertices = mesh->mNumVertices;
    std::cout << "Number of vertices: " << nVertices << std::endl;
    Vertex *vertices = new Vertex [nVertices];
    for( int j = 0; j < nVertices; j++ ){
      vertices[j].position = glm::vec3(
        mesh->mVertices[j].x,
				mesh->mVertices[j].y,
				mesh->mVertices[j].z
      );
      if(mesh->mColors[0])
      {
	      vertices[j].color = glm::vec3(
          mesh->mColors[0][j].r,
				  mesh->mColors[0][j].g,
				  mesh->mColors[0][j].b
        );
      }
      else
      {
	      vertices[j].color = glm::vec3(r,g,b);
      }
      vertices[j].normal = glm::vec3(
        mesh->mNormals[j].x,
				mesh->mNormals[j].y,
				mesh->mNormals[j].z
      );
      if(mesh->mTextureCoords[0])
      {
	      vertices[j].texcoord = glm::vec2(
          mesh->mTextureCoords[0][j].x,
					mesh->mTextureCoords[0][j].y
        );
      }
    }
    int nIndices = mesh->mNumFaces * 3;
    std::cout << "Number of indices: " << nIndices << std::endl;
    unsigned int *indices = new unsigned int [nIndices];
    for( uint32_t j = 0; j < mesh->mNumFaces; j++ )
    {
      aiFace face = mesh->mFaces[j];
      for( int k = 0; k < 3; k++ )
      {
	      indices[j*3+k] = face.mIndices[k];
      }
    }
    meshes[i] = new Mesh(nVertices, vertices,
			nIndices, indices);
    glm::mat4 localT(1.f);
    meshes[i]->SetLocalTransform(localT);
    delete [] vertices;
    delete [] indices;
  }

  localTransform = glm::mat4(1.f);

}
