#pragma once
#include <utility>
#include <shader.h>
#include "object.h"
#include "mesh/model.h"
#include "mesh/model_mapper.h"
#include "mesh/renderable.h"

class Cyclop : public Object {
private:
    Model* m;
public:
    Cyclop() : Object(nullptr), m(ModelMapper::get("cyclops/scene.gltf")) {
        scale = {0.05, 0.05, 0.05};
        u32 transparents = 0;
        for (auto& m : m->meshes) {
            transparents += m.has_transparent;
        }
        printf("Cyclop number of transparent: %u\n", transparents);
        Object::update(0);
    }

    void render(const ppgso::Shader& shader, ToRender& rs) {
        for (auto& mesh : m->meshes) {
            auto it = rs.find({&mesh, &shader});
            if (it != rs.end()) {
                it->second.add_model(model_matrix);
            } else {
                auto r = Renderable(&mesh, &shader, 512);
                r.add_model(model_matrix);
                rs[{&mesh, &shader}] = std::move(r);
            }
        }
    }
};
