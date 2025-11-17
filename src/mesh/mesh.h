#pragma once
#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <ppgso.h>
#include "../types.h"
#include "texture.h"
// based on https://learnopengl.com/Model-Loading/Mesh

// ToDo change design so vertexs might be different for different objects
struct Vertex {
    vec3 pos;
    vec3 norm;
    vec2 uv;
    f32 slope;
    Vertex(vec3 pos) : pos(pos), norm(0, 1, 0), uv(0, 0) {}
    Vertex(vec3 pos, vec3 norm, vec2 uv) : pos(pos), norm(norm), uv(uv) {}
    Vertex() {}
};

class Mesh {
public:
    std::vector<Vertex> vertices;
    std::vector<u32> indices;
    std::vector<Texture> textures;
    u32 vao;

    Mesh(std::vector<Vertex> vertices, std::vector<u32> indices, std::vector<Texture> textures) {
        this->vertices = std::move(vertices);
        this->indices = std::move(indices);
        this->textures = std::move(textures);

        setup_mesh();
    }
    Mesh() {} // creates unusable mesh, has to be reinisialized

    void render(const ppgso::Shader &shader);
private:
    u32 vbo, ebo;
    void setup_mesh();
};