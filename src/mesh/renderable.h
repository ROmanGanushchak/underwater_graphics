#pragma once
#include "lights/light_system.h"
#include "shader.h"
#include "mesh.h"
#include "types.h"
#include <memory>

class RenderableI {
public:
    const Mesh* mesh;
    const ppgso::Shader* shader;
    bool has_transparent;
    u32 max_model_cnt;
    std::vector<mat4> models;
    std::vector<bool> is_infs;
    virtual void clean_one_frame_models(); // is used to delete one-time renders
    virtual void add_model(const mat4& model, bool is_inf=true);
    virtual void render(LightSystem&, f32 t) const = 0;
    virtual void render_single(LightSystem& light, mat4 model) = 0; // for transparent objects, renders a single object
    virtual ~RenderableI() = default;
    RenderableI(const Mesh* mesh, const ppgso::Shader* shader, bool has_transparent, u32 max_model_cnt);
private:
    u32 to_remove_cnt;
};

class Renderable : public RenderableI {
public:
    u32 vao, vbo;
    u32 max_model_cnt;
    bool has_transparent;

    Renderable(const Mesh* mesh, const ppgso::Shader* shader, u32 max_count);
    Renderable() = default; // creates unusable object
    void render_single(LightSystem& light, mat4 model);
    void set_up_uniform() const;
    void render(LightSystem&, f32 t) const;
private:
    void setup_instance_buffer(u32 max_count);
};

class FishRenderable : public Renderable {
public:
    FishRenderable(const Mesh* mesh, const ppgso::Shader* shader, u32 max_count);
    void render(LightSystem&, f32 t) const override;
};

using ToRender = std::map<std::pair<const Mesh*, const ppgso::Shader*>, std::unique_ptr<RenderableI>>;