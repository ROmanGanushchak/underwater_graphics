#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/compatibility.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/epsilon.hpp>
#include <glm/gtc/quaternion.hpp>
#include "glm/gtx/quaternion.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/spline.hpp>

#include "mesh/renderable.h"
#include "fish_group.h"
#include "fish.h"
#include "types.h"

vec3 rotation_from_direction(const vec3& dir);

FishGroup::FishGroup(u32 count, vec3 size) 
    : Object(nullptr)
    , rng(std::random_device{}())
    , speed(2)
    , cur_rot_time(1)
    , rotation_time(1)
    , start_dir(0, 0, 1)
    , tar_dir(1, 0, 0)
    , y_lims(-10+size.y/2,0-size.y/2)
{
    std::normal_distribution<f32> dist_size(100, 20);

    std::uniform_real_distribution<f32> dist_pos[3] = {
        std::uniform_real_distribution<f32>(-size.x/2, size.x/2),
        std::uniform_real_distribution<f32>(-size.y/2, size.y/2),
        std::uniform_real_distribution<f32>(-size.z/2, size.z/2)
    };
    
    for (u32 i=0; i<count; i++) {
        auto f = Fish();
        f.scale = vec3(dist_size(rng));
        f.position = vec3(
            dist_pos[0](rng), 
            dist_pos[1](rng), 
            dist_pos[2](rng)
        );
        add_child(std::make_unique<Fish>(std::move(f)));
    }
}

void FishGroup::update(f32 dt) {
    static std::normal_distribution<f32> rotation_rnd(0, 6.28);
    static std::normal_distribution<f32> rotation_rnd_y(0, 2);
    auto get_current_dir = [&](f32 t) {
        glm::quat rot = glm::rotation(start_dir, tar_dir);
        glm::quat cur_q = glm::slerp(glm::quat(), rot, t);
        return glm::normalize(cur_q * start_dir);
    };

    f32 t = cur_rot_time / rotation_time;
    if ((position.y <= y_lims.first && tar_dir.y < 0) || (position.y >= y_lims.second && tar_dir.y > 0)) {
        tar_dir = get_current_dir(t);
        cur_rot_time = rotation_time + 1; // force to finish current animation
    }
    if (cur_rot_time >= rotation_time) {
        start_dir = tar_dir;
        tar_dir = glm::normalize(tar_dir + vec3(
            rotation_rnd(rng),
            rotation_rnd_y(rng),
            rotation_rnd(rng)
        ));
        if (position.y <= y_lims.first && tar_dir.y < 0)
            tar_dir.y = -tar_dir.y;
        if (position.y >= y_lims.second && tar_dir.y > 0)
            tar_dir.y = -tar_dir.y;

        f32 angle = acos(glm::clamp(glm::dot(start_dir, tar_dir), -1.0f, 1.0f));
        rotation_time = angle * 8;
        cur_rot_time = 0;
        t = 0;
    }

    vec3 cur_dir = get_current_dir(t);
    dassert(!glm::any(glm::isnan(cur_dir)));
    rotation = rotation_from_direction(cur_dir);
    position += cur_dir * speed * dt;
    cur_rot_time += dt;
    Object::update(dt);
}

void FishGroup::render(const ppgso::Shader& shader, ToRender& rs) {
    for (auto& c : childs) {
        c->render(shader, rs);
    }
}

vec3 rotation_from_direction(const vec3& dir) {
    vec3 f = vec3(0.0f, 0.0f, 1.0f);
    vec3 t = glm::normalize(dir);

    f32 dot = glm::clamp(glm::dot(f, t), -1.0f, 1.0f);
    f32 angle = acos(dot);

    vec3 axis = glm::cross(f, t);

    if (glm::dot(axis, axis) < 1e-8f) {
        if (dot > 0.0f) {
            return vec3(0.0f);
        } else {
            return vec3(1.0f, 0.0f, 0.0f) * glm::pi<f32>();
        }
    }

    return glm::normalize(axis) * angle;
}