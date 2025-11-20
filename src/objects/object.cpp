#include "object.h"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/matrix_transform.hpp>

void Object::update(f32 dt) {
    mat4 model(1.0f);

    model = glm::translate(model, position);
    model = glm::rotate(model, rotation.x, vec3(1,0,0));
    model = glm::rotate(model, rotation.y, vec3(0,1,0));
    model = glm::rotate(model, rotation.z, vec3(0,0,1));
    model = glm::scale(model, scale);
    model_matrix = model;
}
