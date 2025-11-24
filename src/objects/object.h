#pragma once
#include <map>
#include <memory>
#include "mesh/renderable.h"
#include "shader.h"
#include "types.h"

class Mash;
class Renderable;
using ToRender = std::map<std::pair<const Mesh*, const ppgso::Shader*>, Renderable>;

class Object {
public:
    vec3 position = {0, 0, 0};
    vec3 rotation = {0, 0, 0};
    vec3 scale = {1, 1, 1};
    mat4 model_matrix = mat4(1);

    Object(Object* parent);
    virtual ~Object() = default;
    Object(Object&& other) noexcept;

    virtual void update(f32 dt);
    static mat4 create_model(vec3 pos, vec3 rotation, vec3 scale);
    void add_child(std::unique_ptr<Object> child);
private:
    Object* parent = nullptr;
    std::vector<std::unique_ptr<Object>> childs;
};
