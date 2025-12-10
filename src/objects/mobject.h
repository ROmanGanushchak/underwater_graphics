#pragma once
#include <shader.h>
#include <utility>
#include "object.h"
#include "mesh/model.h"
#include "mesh/model_mapper.h"
#include "mesh/renderable.h"

class MObject : public Object {
private:
    Model* m;
public:
    MObject(const std::string& s, Object* parent=nullptr) : Object(parent), m(ModelMapper::get(s)) {
        Object::update(0);
    }

    void render(const ppgso::Shader& shader, ToRender& rs) {
        static bool is_first = true;
        if (is_first) {
            printf("plant mesh count: %d\n", m->meshes.size());
            is_first = false;
        }

        for (auto& mesh : m->meshes) {
            auto it = rs.find({&mesh, &shader});
            if (it != rs.end()) {
                it->second.add_model(model_matrix);
            } else {
                auto r = Renderable(&mesh, &shader, 5012);
                r.add_model(model_matrix);
                rs[{&mesh, &shader}] = std::move(r);
            }
        }
    }
};
