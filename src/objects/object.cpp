#include "object.h"
#include <memory>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/matrix_transform.hpp>

Object::Object(Object* parent) : parent(parent) {  }

Object::Object(Object&& other) noexcept
    : position(other.position),
        rotation(other.rotation),
        scale(other.scale),
        model_matrix(other.model_matrix),
        parent(other.parent),
        childs(std::move(other.childs))   // safe, vector<unique_ptr> has move
{
    other.parent = nullptr;
}


void Object::add_child(std::unique_ptr<Object> child) {
    child->parent = this;
    childs.push_back(std::move(child));
}

void Object::update(f32 dt) {
    model_matrix = create_model(position, rotation, scale);
    if (parent)
        model_matrix = parent->model_matrix * model_matrix;

    for (auto& child : childs) {
        child->update(dt);
    }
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
