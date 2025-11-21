#pragma once
#include <memory>
#include <vector>
#include <shader.h>
#include "types.h"
#include "texture.h"
// based on https://learnopengl.com/Model-Loading/Mesh

// ToDo change design so vertexs might be different for different objects
const u32 VERTEX_ATTRIB_CNT = 3;
struct Vertex {
    vec3 pos;
    vec3 norm;
    vec2 uv;
    Vertex(vec3 pos) : pos(pos), norm(0, 1, 0), uv(0, 0) {}
    Vertex(vec3 pos, vec3 norm, vec2 uv) : pos(pos), norm(norm), uv(uv) {}
    Vertex(f32 x, f32 y, f32 z, f32 nx, f32 ny, f32 nz, f32 u, f32 v)
        : pos(x, y, z), norm(nx, ny, nz), uv(u, v) {}
    Vertex() {}
    static void setup_vertix_attributes();
};

class MeshMapper;

class Mesh {
public:
    static MeshMapper mapper;
    std::vector<Vertex> vertices;
    std::vector<u32> indices;
    std::vector<Texture*> textures;
    u32 vao;

    Mesh(std::vector<Vertex> vertices, std::vector<u32> indices, std::vector<Texture*> textures) {
        this->vertices = std::move(vertices);
        this->indices = std::move(indices);
        this->textures = std::move(textures);

        setup_mesh();
    }
    Mesh() {} // creates unusable mesh, has to be reinisialized
    void bind_textures(const ppgso::Shader& shader) const;
    void render(const ppgso::Shader& shader) const;
    u32 get_vbo() const { return vbo; }
    u32 get_ebo() const { return ebo; }
private:
    u32 vbo, ebo;
    void setup_mesh();
};

class MeshMapper {
public:
    std::map<std::string, std::unique_ptr<Mesh>> mapper;
    Mesh* get(const std::string& id);
    void set(const std::string& id, std::unique_ptr<Mesh>);
    void clean_up();
    // void remove(const std::string& id); // ToThink!
};