"class Renderable {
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
};"

renderable is just a class that stores mesh and shader and is being called to render the object, the key part is that it does not call render once per object but instead it uses instancing to render all instances of single mesh at ones, each instance of Renderable stores 2 parameters, model_matrix and is_inf, they are immutable, when u create new instance using create_model, u send model and is_inf, if is_inf is true(default value) then this object will render indefinetly until the program ends, if it is false, then it will only be rendered once, if the model matrix of object might change then also call add_model with is_inf=false, and call the first render call (particles.render) from scene.render instead of scene.constructor, because all .render called in constructor are static meshes that do not change over time, if there is ever need to work with different shader, instancing is required from shader as well, in case of main shader it is layout "layout (location = 5) in vec4 model1;layout (location = 6) in vec4 model2;layout (location = 7) in vec4 model3;layout (location = 8) in vec4 model4;" to send model_matrix to shader, the example setup of the thing is shown in Renderable::setup_instance_buffer. Renderable's single instance always stores just a single model matrix. If there is a need to add some variable that is cross instances, for example some animation time, to send it as uniform variable, the simplest way is to create new custom render that inherets from main render and which overwrites Redner::render() to set up additional uniforms
Inheretence example:
```
class FishRenderable : public Renderable {
public:
    FishRenderable(const Mesh* mesh, const ppgso::Shader* shader, u32 max_count); // may add some additional parameters to store for all instances that will be rendered
    void render(LightSystem& light, f32 t) const override {
        printf("Fish render called\n");
        shader->use();
        shader->setUniform("isFishAnimation", true); // set up additional uniform

        Renderable::render(light, t); // call parent Renderable, it will do the job, for original main shader
        shader->setUniform("isFishAnimation", false);
    }
};
```

Usage example
```
Somewhere in Object
    void render(const ppgso::Shader& shader, ToRender& rs) {
        for (auto& mesh : m->meshes) {
            auto it = rs.find({&mesh, &shader});
            if (it != rs.end()) {
                it->second->add_model(model_matrix); // adding new instance to already existing Renderable
            } else {
                std::unique_ptr<Renderable> r = std::make_unique<FishRenderable>(&mesh, &shader, 512); 
                // now r is a pointer to FishRenderable, but it has type *Renderable so it can be written to ToRender

                r->add_model(model_matrix);
                rs[{&mesh, &shader}] = std::move(r);
            }
        }
    }

```

in case of particle certainly make it temporary (is_inf=false), if Renderable is to paintful to use u can just write the render manually with opengl, as long as it is not transparent it should work correctly, when i was writting it i was doing it mostly for my usecases and when i need to modify it i did, so if u find that something is missing then it probably is and u can try to change it

Slight note, evenso Renderable has Shader as a parameter in fact it is mostly written to work with main shader, and assumes a lot of thing as of main shader, it send uniform names as in main shader, it assumes layout as in main shader, so if there is very different shader i would either play with inheretence to make make a second Renderable that inherets RenderableI and performs its own render for different type of shader

a side note, i would consider moving depth_render to Renderable from Scene::render to use instancing, because currently by iterating over each mesh and each of its instance u are not using instancing at all, that kind of kills the idea of Renderable