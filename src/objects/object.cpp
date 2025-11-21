#include "object.h"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/matrix_transform.hpp>

void Object::update(f32 dt) {
    model_matrix = create_model(position, rotation, scale);
}

mat4 Object::create_model(vec3 pos, vec3 rotation, vec3 scale) {
    mat4 model(1.0f);

    model = glm::translate(model, pos);
    model = glm::rotate(model, rotation.x, vec3(1,0,0));
    model = glm::rotate(model, rotation.y, vec3(0,1,0));
    model = glm::rotate(model, rotation.z, vec3(0,0,1));
    model = glm::scale(model, scale);
    return model;
}
