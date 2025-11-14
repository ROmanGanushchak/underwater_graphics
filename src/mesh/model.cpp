#include "model.h"
#include "mesh/texture.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

void Model::load_model(const std::string &path) {
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
        return;
    }
    directory = path.substr(0, path.find_last_of('/'));
    processNode(scene->mRootNode, scene);
}

void Model::processNode(aiNode *node, const aiScene *scene)  {
    for(u32 i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(process_mesh(mesh, scene));
    }

    for(u32 i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene);
    }
}

void Model::render(ppgso::Shader &shader) {
    for(u32 i = 0; i < meshes.size(); i++)
        meshes[i].render(shader);
}

Mesh Model::process_mesh(aiMesh *mesh, const aiScene *scene) {
    std::vector<Vertex> vertices;
    std::vector<u32> indices;
    std::vector<Texture> textures;

    for(u32 i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex;
        vertex.pos = vec3(
            mesh->mVertices[i].x, 
            mesh->mVertices[i].y, 
            mesh->mVertices[i].z
        );
        if (mesh->HasNormals())
            vertex.norm = vec3(
                mesh->mNormals[i].x, 
                mesh->mNormals[i].y, 
                mesh->mNormals[i].z
            );
        else
            vertex.norm = vec3(0, 0, 0);

        if (mesh->mTextureCoords[0])
            vertex.uv = vec2(
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y
            );
        else
            vertex.uv = glm::vec2(0.0f, 0.0f);
        
        vertices.push_back(vertex);
    }

    for (u32 i = 0; i < mesh->mNumFaces; i++) {
        aiFace face = mesh->mFaces[i];
        for (u32 j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);        
    }
    aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];    
    
    std::vector<Texture> diffuse_maps = load_material_textures(material, aiTextureType_DIFFUSE, TextureType::DIFFUSE);
    textures.insert(textures.end(), diffuse_maps.begin(), diffuse_maps.end());

    std::vector<Texture> specular_maps = load_material_textures(material, aiTextureType_SPECULAR, TextureType::SPECTACULAR);
    textures.insert(textures.end(), specular_maps.begin(), specular_maps.end());

    std::vector<Texture> normal_maps = load_material_textures(material, aiTextureType_HEIGHT, TextureType::NORMAL);
    textures.insert(textures.end(), normal_maps.begin(), normal_maps.end());

    std::vector<Texture> height_maps = load_material_textures(material, aiTextureType_AMBIENT, TextureType::HEIGHT);
    textures.insert(textures.end(), height_maps.begin(), height_maps.end());
    
    return Mesh(vertices, indices, textures);
}

std::vector<Texture> Model::load_material_textures(
    aiMaterial *mat,
    aiTextureType type,
    TextureType cust_type
) {
    std::vector<Texture> result;
    for (u32 i = 0; i < mat->GetTextureCount(type); i++) {
        aiString str;
        mat->GetTexture(type, i, &str);

        std::string full_path = directory + "/" + str.C_Str();

        Texture& tex = Texture::mapper.get(full_path.c_str());
        tex.type = cust_type;
        result.push_back(tex);
    }

    return result;
}
