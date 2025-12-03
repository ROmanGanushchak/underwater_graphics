#pragma once
#include <memory>
#include <shader.h>
#include <utility>
#include "object.h"
#include "mesh/model.h"
#include "mesh/model_mapper.h"
#include "mesh/renderable.h"

class MushTree : public Object {
private:
    Model* m;
public:
    MushTree() : Object(nullptr), m(ModelMapper::get("oxygen_plant/scene.gltf")) {
        scale = {5000, 5000, 5000};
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
};