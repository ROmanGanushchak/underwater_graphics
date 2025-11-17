#include "mesh.h"
#include <string>

void Mesh::render(const ppgso::Shader &shader) {
    shader.use();
    u32 diffuse_nr = 1,
        specular_nr = 1,
        normal_nr = 1,
        height_nr = 1;

    for (u32 i = 0; i < textures.size(); i++) {
        glActiveTexture(GL_TEXTURE0 + i);
        u32 number;

        switch (textures[i].type) {
        case TextureType::DIFFUSE:
            number = diffuse_nr++;
            break;
        case TextureType::SPECTACULAR:
            number = specular_nr++;
            break;
        case TextureType::NORMAL:
            number = normal_nr++;
            break;
        case TextureType::HEIGHT:
            number = height_nr++;
            break;
        };

        std::string uniform_name = to_string(textures[i].type) + std::to_string(number);
        u32 loc = glGetUniformLocation(shader.getProgram(), uniform_name.c_str());
        glUniform1i(loc, i);

        glBindTexture(GL_TEXTURE_2D, textures[i].id);
    }

    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, (u32)indices.size(), GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
}

void Mesh::setup_mesh() {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);  

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);	
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(1);	
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, norm));
    glEnableVertexAttribArray(2);	
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
    
    // new
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, slope));

    glBindVertexArray(0);
}