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
public:
    f32 remaining_lifetime;
    f32 grav = -9.8f;
    vec3 speed;

    f32 radius = 0.3f;

    Particle(std::string model_name, f32 lifetime)
        : Object(nullptr),
        m(ModelMapper::get(model_name)),
        remaining_lifetime(lifetime) 
    {
        scale = {1.0f, 1.0f, 1.0f};
        Object::update(0);
    }

    void render(const ppgso::Shader& shader, ToRender& rs) override; 

    void update(f32 dt) override;
};