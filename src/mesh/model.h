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
    std::vector<Mesh> meshes;
    std::string directory;

    Model(const std::string &path, bool gamma = false) {
        load_model(path);
    }
    void render(const ppgso::Shader &shader);
    static std::vector<Mesh> to_meshes(Model model);
private:
    void load_model(const std::string &path);
    void processNode(aiNode *node, const aiScene *scene, mat4 parent_transform);
    Mesh process_mesh(aiMesh *mesh, const aiScene *scene, mat4 transform);
    std::vector<Texture*> load_material_textures(aiMaterial *mat, aiTextureType type, TextureType cust_type);
};
