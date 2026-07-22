#pragma once

#include "ENGINE/Mesh.hpp"
#include "assimp/mesh.h"
#include "assimp/scene.h"


class Model
{
    public:
        Model(char *path, std::shared_ptr<Shader> program)
        {
            loadModel(path);

            for (int i = 0; i < meshes.size(); i++)
            {
                meshes[i].setShaderProgram(program);
            }
        }
        void Draw();
    private:

        std::vector<Mesh> meshes;
        std::string directory;
        std::vector<Texture> textures_loaded;

        void loadModel(std::string path);
        void processNode(aiNode *node, const aiScene *scene);
        Mesh processMesh(aiMesh *mesh, const aiScene *scene);
        std::vector<Texture> loadMaterialTextures(aiMaterial *mat, aiTextureType type, std::string typeName);
};
