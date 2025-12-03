#pragma once
#include "lights/light_system.h"
#include "shader.h"
#include "mesh.h"
#include "types.h"
#include <memory>

// Not used yet
/*class RenderableI {
public:
    bool has_transparent;
    u32 max_model_cnt;
    virtual void clean_one_frame_models() = 0;
    virtual void set_up_uniform() const = 0;
    virtual void render(LightSystem&, f32 t) const = 0;
    virtual ~RenderableI();
    RenderableI(bool has_transparent, u32 max_model_cnt)
        : has_transparent(has_transparent), 
        max_model_cnt(max_model_cnt) {}
};*/

class Renderable {
public:
    const Mesh* mesh;
    const ppgso::Shader* shader;
    std::vector<mat4> models;
    std::vector<bool> is_infs;
    u32 vao, vbo;
    u32 max_model_cnt;
    bool has_transparent;

    Renderable(const Mesh* mesh, const ppgso::Shader* shader, u32 max_count);
    Renderable() = default; // creates unusable object
    void add_model(const mat4& model, bool is_inf=true);
    void render_single(LightSystem& light, mat4 model);
    virtual void set_up_uniform() const;
    virtual void render(LightSystem&, f32 t) const;
    virtual void clean_one_frame_models();
private:
    u32 to_remove_cnt;
    void setup_instance_buffer(u32 max_count);
};

class FishRenderable : public Renderable {
public:
    FishRenderable(const Mesh* mesh, const ppgso::Shader* shader, u32 max_count);
    void render(LightSystem&, f32 t) const override;
};

using ToRender = std::map<std::pair<const Mesh*, const ppgso::Shader*>, std::unique_ptr<Renderable>>;