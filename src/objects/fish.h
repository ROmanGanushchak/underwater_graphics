#pragma once
#include <memory>
#include "mesh/renderable.h"
#include "object.h"
#include "mesh/model.h"
#include "mesh/model_mapper.h"
#include "types.h"

class Fish : public Object {
private:
    Model* m;
public:
    Fish() : Object(nullptr), m(ModelMapper::get("fish/scene.gltf")) {
        Object::update(0);
    }

    void render(const ppgso::Shader& shader, ToRender& rs) {
        for (auto& mesh : m->meshes) {
            auto it = rs.find({&mesh, &shader});
            if (it != rs.end()) {
                it->second->add_model(model_matrix, false);
            } else {
                auto r = std::make_unique<Renderable>(
                    &mesh, &shader, 512);
                r->add_model(model_matrix, false);
                rs[{&mesh, &shader}] = std::move(r);
            }
        }
    }
};
