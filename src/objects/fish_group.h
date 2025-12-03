#pragma once
#include "glm/detail/func_geometric.hpp"
#include "mesh/renderable.h"
#include "object.h"
#include "fish.h"
#include "objects/object.h"
#include "shader.h"
#include "types.h"
#include <memory>
#include <random>
#include <shaders/batch_vert_glsl.h>
#include <shaders/first_uv_frag_glsl.h>

vec3 rotation_from_direction(const vec3& dir);

class FishGroup : public Object {
public:
    FishGroup(u32 count, vec3 size);
    void update(f32 dt) override;
    void render(const ppgso::Shader& shader, ToRender& rs) override;
private:
    std::mt19937 rng;
    vec3 tar_dir;
    vec3 start_dir;
    f32 rotation_time;
    f32 cur_rot_time;
    f32 speed;
    std::pair<f32, f32> y_lims;
};