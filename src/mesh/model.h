#pragma once
#include <string>
#include <assimp/material.h>
#include <vector>
#include "mesh.h"
#include "texture.h"
// based on https://learnopengl.com/Model-Loading/Model

struct aiNode;
struct aiMesh;
struct aiScene;

class Model {
public: 
    std::vector<Texture> textures_loaded;
    std::vector<Mesh> meshes;
    std::string directory;
    bool gamma;

    Model(const std::string &path, bool gamma = false) : gamma(gamma) {
        load_model(path);
    }
    void render(const ppgso::Shader &shader);
private:
    void load_model(const std::string &path);
    void processNode(aiNode *node, const aiScene *scene, mat4 parent_transform);
    Mesh process_mesh(aiMesh *mesh, const aiScene *scene, mat4 transform);
    std::vector<Texture> load_material_textures(aiMaterial *mat, aiTextureType type, TextureType cust_type);
};