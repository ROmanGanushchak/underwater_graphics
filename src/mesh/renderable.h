#pragma once
#include "lights/light_system.h"
#include "shader.h"
#include "mesh.h"
#include "types.h"

class Renderable {
public:
    const Mesh* mesh;
    const ppgso::Shader* shader;
    std::vector<mat4> models;
    u32 vao, vbo;
    u32 max_model_cnt;
    bool has_transparent;

    Renderable(const Mesh* mesh, const ppgso::Shader* shader, u32 max_count);
    Renderable() = default; // creates unusable object
    void add_model(const mat4& model);
    void render_single(LightSystem& light, mat4 model);
    void render(LightSystem&) const;
private:
    void setup_instance_buffer(u32 max_count);
};

using ToRender = std::map<std::pair<const Mesh*, const ppgso::Shader*>, Renderable>;