#include <cassert>
#include <memory>
#include <string>
#include <shader.h>
#include "mesh.h"

void Vertex::setup_vertix_attributes() {
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), (void*)offsetof(Vertex, pos));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), (void*)offsetof(Vertex, norm));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), (void*)offsetof(Vertex, uv));
    
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), (void*)offsetof(Vertex, tan));
    
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), (void*)offsetof(Vertex, bitan));
}

void Mesh::render(const ppgso::Shader& shader) const {
    shader.use();
    bind_textures(shader);

    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, (u32)indices.size(), GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
}

void Mesh::bind_textures(const ppgso::Shader& shader) const {
    u32 diffuse_nr = 1,
        specular_nr = 1,
        normal_nr = 1,
        height_nr = 1;

    for (u32 i = 0; i < textures.size(); i++) {
        glActiveTexture(GL_TEXTURE0 + i);
        u32 number;
        switch (textures[i]->type) {
        case TextureType::DIFFUSE:
            number = diffuse_nr++;
            break;
        case TextureType::SPECULAR:
            number = specular_nr++;
            break;
        case TextureType::NORMAL:
            number = normal_nr++;
            break;
        case TextureType::HEIGHT:
            number = height_nr++;
            break;
        };
        
        std::string uniform_name = to_string(textures[i]->type) + std::to_string(number);
        shader.setUniform(uniform_name, (i32)i);
        glBindTexture(GL_TEXTURE_2D, textures[i]->id);
    }
}

void Mesh::setup_mesh() {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);  

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(u32), &indices[0], GL_STATIC_DRAW);

    Vertex::setup_vertix_attributes();
    
    glBindVertexArray(0);
}


Mesh* MeshMapper::get(const std::string& id) {
    auto it = mapper.find(id);
    if (it != mapper.end())
        return it->second.get();
    return nullptr;
}

void MeshMapper::set(const std::string& id, std::unique_ptr<Mesh> mesh) {
    mapper[id] = std::move(mesh);
}

void MeshMapper::clean_up() {
    mapper.clear();
}


void Mesh::render_depth_only(const ppgso::Shader& shader) const {
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}