#pragma once
#include <string>
#include <vector>
#include "mesh.h"
// based on https://learnopengl.com/Model-Loading/Model

class Model {
public: 
    std::vector<Texture> textures_loaded;
    std::vector<Mesh> meshes;
    std::string directory;
    bool gamma;

    Model(const std::string &path, bool gamma = false) : gamma(gamma) {
        load_model(path);
    }
    void render(ppgso::Shader &shader);
private:
    void load_model(const std::string &path);
    void processNode(aiNode *node, const aiScene *scene);
    Mesh process_mesh(aiMesh *mesh, const aiScene *scene);
    std::vector<Texture> load_material_textures(aiMaterial *mat, aiTextureType type, TextureType cust_type);
};