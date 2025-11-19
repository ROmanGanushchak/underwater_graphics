#pragma once
#include "shader.h"
#include "object.h"
#include "mesh/model.h"
#include "mesh/model_mapper.h"

class Cyclop : public Object {
private:
    Model* m = nullptr;
public:
    Cyclop() {
        m = ModelMapper::get("cyclops/scene.gltf");
        scale = {0.05, 0.05, 0.05};
        Object::update(0);
    }

    void render(const ppgso::Shader& shader) override {
        shader.setUniform("model", model_matrix);
        m->render(shader);
    }
};
