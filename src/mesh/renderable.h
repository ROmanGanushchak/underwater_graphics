#pragma once
#include "lights/light_system.h"
#include "shader.h"
#include "mesh.h"
#include "types.h"

class Renderable {
public:
    const Mesh* mesh;
    const ppgso::Shader* shader;
    u32 max_model_cnt;
    std::vector<mat4> models;
    std::vector<bool> is_infs;
    u32 vao, vbo;
    bool has_transparent;

    Renderable(const Mesh* mesh, const ppgso::Shader* shader, u32 max_count);
    Renderable() = default; // creates unusable object
    void add_model(const mat4& model, bool is_inf = true);
    void render_single(LightSystem& light, mat4 model);
    void render(LightSystem&) const;
    void clean_one_frame_models();
private:
    u32 to_remove_cnt;
    void setup_instance_buffer(u32 max_count);
};

using ToRender = std::map<std::pair<const Mesh*, const ppgso::Shader*>, Renderable>;