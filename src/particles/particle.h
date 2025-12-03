#pragma once
#include <memory>
#include <shader.h>
#include <utility>
#include "../objects/object.h"
#include "mesh/model.h"
#include "mesh/model_mapper.h"
#include "mesh/renderable.h"

class Particle : public Object {
private:
    Model* m;
    f32 remaining_lifetime;
public:
    Particle(std::string model_name, f32 lifetime)
        : Object(nullptr),
        m(ModelMapper::get(model_name)),
        remaining_lifetime(lifetime) 
    {
        scale = {1.0f, 1.0f, 1.0f};
        Object::update(0);
    }

    void render(const ppgso::Shader& shader, ToRender& rs) {
        for (auto& mesh : m->meshes) {
            auto it = rs.find({&mesh, &shader});
            if (it != rs.end()) {
                it->second->add_model(model_matrix);
            } else {
                auto r = std::make_unique<Renderable>(&mesh, &shader, 512);
                r->add_model(model_matrix);
                rs[{&mesh, &shader}] = std::move(r);
            }
        }
    }

    void update(f32 dt) override;
};