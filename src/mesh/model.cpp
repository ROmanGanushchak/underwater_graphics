#include <iostream>
#include <sstream>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "texture.h"
#include "model.h"

// to resolve space problem during texture path decoding
std::string url_decode(const std::string& s) {
    std::string result;
    result.reserve(s.size());

    for (usize i = 0; i < s.size(); i++) {
        if (s[i] == '%' && i + 2 < s.size()) {
            u32 value = 0;
            std::stringstream ss;
            ss << std::hex << s.substr(i + 1, 2);
            ss >> value;
            result += static_cast<char>(value);
            i += 2;
        } else if (s[i] == '+') {
            result += ' ';
        } else {
            result += s[i];
        }
    }
    return result;
}

std::string get_directory(const std::string& path) {
    usize pos1 = path.find_last_of('/');
    usize pos2 = path.find_last_of('\\');

    usize pos = std::string::npos;

    if (pos1 != std::string::npos && pos2 != std::string::npos)
        pos = std::max(pos1, pos2);
    else if (pos1 != std::string::npos)
        pos = pos1;
    else if (pos2 != std::string::npos)
        pos = pos2;

    assert(pos != std::string::npos);
    return path.substr(0, pos);
}

mat4 ai_mat4_to_glm(const aiMatrix4x4& m) {
    mat4 r;
    r[0][0] = m.a1; r[1][0] = m.a2; r[2][0] = m.a3; r[3][0] = m.a4;
    r[0][1] = m.b1; r[1][1] = m.b2; r[2][1] = m.b3; r[3][1] = m.b4;
    r[0][2] = m.c1; r[1][2] = m.c2; r[2][2] = m.c3; r[3][2] = m.c4;
    r[0][3] = m.d1; r[1][3] = m.d2; r[2][3] = m.d3; r[3][3] = m.d4;
    return r;
}

void Model::load_model(const std::string &path) {
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, 
        aiProcess_Triangulate 
        | aiProcess_GenSmoothNormals
        | aiProcess_FlipUVs 
        | aiProcess_CalcTangentSpace);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cout << "Error during model loading: " << importer.GetErrorString() << std::endl;
        return;
    }

    directory = get_directory(path);
    
    processNode(scene->mRootNode, scene, mat4(1));
}

void Model::processNode(aiNode *node, const aiScene *scene, mat4 parent_transform)  {
    mat4 global = parent_transform * ai_mat4_to_glm(node->mTransformation);
    for (u32 i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(process_mesh(mesh, scene, global));
    }

    for (u32 i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene, global);
    }
}

void Model::render(const ppgso::Shader &shader) {
    for(u32 i = 0; i < meshes.size(); i++)
        meshes[i].render(shader);
}

Mesh Model::process_mesh(aiMesh *mesh, const aiScene *scene, mat4 transform) {
    std::vector<Vertex> vertices;
    std::vector<u32> indices;
    std::vector<Texture*> textures;
    mat3 normal_transform = mat3(glm::transpose(glm::inverse(transform)));

    for(u32 i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex;
        vertex.pos = vec3(transform * vec4(
            mesh->mVertices[i].x, 
            mesh->mVertices[i].y, 
            mesh->mVertices[i].z,
            1
        ));
        if (mesh->HasNormals())
            vertex.norm = normal_transform * vec3(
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

        if (mesh->mTangents) {
            vec3 T = vec3(
                mesh->mTangents[i].x,
                mesh->mTangents[i].y,
                mesh->mTangents[i].z
            );
            vertex.tan = normalize(normal_transform * T);
            vertex.tan = normalize(vertex.tan - vertex.norm * dot(vertex.tan, vertex.norm));
        } else
            vertex.tan = vec3(1, 0, 0);

        if (mesh->mBitangents) {
            vec3 B = vec3(
                mesh->mBitangents[i].x,
                mesh->mBitangents[i].y,
                mesh->mBitangents[i].z
            );
            vertex.bitan = normalize(normal_transform * B);
        } else
            vertex.bitan = vec3(0, 1, 0);
        
        vertices.push_back(vertex);
    }

    for (u32 i = 0; i < mesh->mNumFaces; i++) {
        aiFace face = mesh->mFaces[i];
        for (u32 j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);        
    }
    aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];    
    std::vector<Texture*> diffuse_maps = load_material_textures(material, aiTextureType_DIFFUSE, TextureType::DIFFUSE);
    textures.insert(textures.end(), diffuse_maps.begin(), diffuse_maps.end());
    bool has_transparent = false;
    for (auto t : diffuse_maps)
        has_transparent |= t->has_alpha;

    std::vector<Texture*> specular_maps = load_material_textures(material, aiTextureType_SPECULAR, TextureType::SPECULAR);
    textures.insert(textures.end(), specular_maps.begin(), specular_maps.end());

    std::vector<Texture*> normal_maps = load_material_textures(material, aiTextureType_HEIGHT, TextureType::NORMAL);
    textures.insert(textures.end(), normal_maps.begin(), normal_maps.end());

    std::vector<Texture*> height_maps = load_material_textures(material, aiTextureType_AMBIENT, TextureType::HEIGHT);
    textures.insert(textures.end(), height_maps.begin(), height_maps.end());
        
    vec4 fallback_color = vec4(1.0f);
    aiColor4D color;
    if (AI_SUCCESS == material->Get(AI_MATKEY_COLOR_DIFFUSE, color))
        fallback_color = vec4(color.r, color.g, color.b, color.a);

    f32 opacity = 1.0f;
    if (AI_SUCCESS == material->Get(AI_MATKEY_OPACITY, opacity))
        fallback_color.a *= opacity;

    has_transparent |= fallback_color.a < 1;

    bool has_bump = !normal_maps.empty() 
        && mesh->mTangents != nullptr && mesh->mBitangents != nullptr
        && mesh->mTextureCoords[0] != nullptr;

    Mesh out_mesh(vertices, indices, textures, fallback_color, !diffuse_maps.empty(), has_transparent);
    out_mesh.has_bump = has_bump;
    return out_mesh;
}

std::vector<Texture*> Model::load_material_textures(
    aiMaterial *mat,
    aiTextureType type,
    TextureType cust_type
) {
    std::vector<Texture*> result;
    for (u32 i = 0; i < mat->GetTextureCount(type); i++) {
        aiString str;
        mat->GetTexture(type, i, &str);

        std::string name = url_decode(str.C_Str());
        std::string full_path = directory + "/" + name;

        Texture* tex = Texture::mapper.get(full_path.c_str());
        tex->type = cust_type;
        result.push_back(tex);
    }

    return result;
}

std::vector<Mesh> to_meshes(Model model) {
    return std::move(model.meshes);
}
