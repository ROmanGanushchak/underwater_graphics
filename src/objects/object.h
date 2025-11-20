#pragma once
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/matrix_transform.hpp>

#include "shader.h"
#include "types.h"

class Object {
public:
    vec3 position = {0, 0, 0};
    vec3 rotation = {0, 0, 0};
    vec3 scale = {1, 1, 1};
    mat4 model_matrix = mat4(1);

    virtual ~Object() = default;
    virtual void render(const ppgso::Shader& shader) = 0;
    virtual void update(f32 dt) {
        mat4 model(1.0f);

        model = glm::translate(model, position);
        model = glm::rotate(model, rotation.x, vec3(1,0,0));
        model = glm::rotate(model, rotation.y, vec3(0,1,0));
        model = glm::rotate(model, rotation.z, vec3(0,0,1));
        model = glm::scale(model, scale);
        model_matrix = model;
    }
};
