#include <random>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/geometric.hpp>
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

FishGroup::FishGroup(u32 count, vec3 size, u32 seed) 
    : Object(nullptr)
    , rng((seed == 0) ? std::random_device{}() : seed)
    , normal_speed(2)
    , cur_rot_time(1)
    , rotation_time(1)
    , start_dir(0, 0, 1)
    , tar_dir(1, 0, 0)
    , y_lims(std::min(-20+size.y/2, -1-size.y/2),-1-size.y/2)
    , is_avoiding(false)
    , speed(0)
{
    static std::normal_distribution<f32> dist_size(100, 20);

    static std::uniform_real_distribution<f32> dist_pos[3] = {
        std::uniform_real_distribution<f32>(-size.x/2, size.x/2),
        std::uniform_real_distribution<f32>(-size.y/2, size.y/2),
        std::uniform_real_distribution<f32>(-size.z/2, size.z/2)
    };

    static auto key_frame_cnts_rng = std::uniform_int_distribution<u32>(1, 5);
    f32 max_size = std::max(std::max(size.x, size.y), size.z);
    static auto offset_rng = std::uniform_real_distribution<f32>(-0.5, 0.5);
    static auto rotation_rng = std::uniform_real_distribution<f32>(-0.5, 0.5);
    static auto speed_rng = std::uniform_real_distribution<f32>(0.1, 0.3);

    for (u32 i=0; i<count; i++) {
        u32 kfs_cnt = key_frame_cnts_rng(rng);
        kfs_cnt += kfs_cnt == 1;
        std::vector<FishKeyFrame> kfs; kfs.reserve(kfs_cnt);
        for (u32 i=0; i<kfs_cnt; i++) {
            kfs.emplace_back(
                vec3(offset_rng(rng), offset_rng(rng), offset_rng(rng)),
                i,
                rotation_rng(rng),
                speed_rng(rng)
            );
        }
        auto anim = FishAnimation(std::move(kfs), 1);
        auto f = Fish(std::move(anim), this);
        f.scale = vec3(dist_size(rng));
        f.set_position(vec3(
            dist_pos[0](rng), 
            dist_pos[1](rng), 
            dist_pos[2](rng)
        ));
        add_child(std::make_unique<Fish>(std::move(f)));
    }
}

void FishGroup::update(f32 dt) {
    const f32 MAX_TURN_ANGLE = glm::radians(80.0f);
    static std::normal_distribution<f32> rotation_rnd(0, 6.28);
    static std::normal_distribution<f32> rotation_rnd_y(0, 2);
    static const auto get_current_dir = [&](f32 t) {
        glm::quat rot = glm::rotation(start_dir, tar_dir);
        glm::quat cur_q = glm::slerp(glm::quat(), rot, t);
        return glm::normalize(cur_q * start_dir);
    };

    f32 t = cur_rot_time / rotation_time;
    bool is_cam_close = glm::distance(cam_pos, position) < cam_scare_distance;
    bool is_avoiding_change = is_cam_close ^ is_avoiding;
    is_avoiding = is_cam_close;
    if (position.y <= y_lims.first || position.y >= y_lims.second || is_avoiding_change) {
        start_dir = get_current_dir(t);
        speed = normal_speed;

        if (position.y <= y_lims.first)
            tar_dir = glm::normalize(vec3(start_dir.x, 0.5f, start_dir.z));
        else if (position.y >= y_lims.second)
            tar_dir = glm::normalize(vec3(start_dir.x, -0.5f, start_dir.z));
        else if (is_avoiding_change && is_avoiding) {
            tar_dir = glm::normalize(position - cam_pos);
            if (position.y + tar_dir.y * 0.5f > y_lims.second)
                tar_dir.y = glm::min(0.0f, tar_dir.y);
            speed = normal_speed * scare_speed_multiplier;
        }
        cur_rot_time = 0;
        t = 0;
        rotation_time = 0.3f;
    } else if (cur_rot_time >= rotation_time) {
        start_dir = tar_dir;
        if (is_avoiding) {
            tar_dir = glm::normalize(position - cam_pos);
            if (position.y + tar_dir.y * 0.5f > y_lims.second)
                tar_dir.y = glm::min(0.0f, tar_dir.y);
            speed = normal_speed * scare_speed_multiplier;
            cur_rot_time = 0;
            t = 0;
            rotation_time = 0.3f;
        } else {
            tar_dir = glm::normalize(tar_dir + vec3(
                rotation_rnd(rng),
                rotation_rnd_y(rng),
                rotation_rnd(rng)
            ));
            f32 dotp = glm::clamp(glm::dot(start_dir, tar_dir), -1.0f, 1.0f);
            f32 angle = acos(dotp);
            if (angle > MAX_TURN_ANGLE) {
                glm::vec3 axis = glm::cross(start_dir, tar_dir);
                if (glm::length2(axis) < 1e-6f)
                    axis = glm::vec3(0,1,0);
                tar_dir = glm::normalize(glm::angleAxis(MAX_TURN_ANGLE, axis) * start_dir);
            }

            rotation_time = angle * 8;
            speed = normal_speed;

            cur_rot_time = 0;
            t = 0;
        }
    }

    vec3 cur_dir = get_current_dir(t);
    dassert(!glm::any(glm::isnan(cur_dir)));
    rotation = rotation_from_direction(cur_dir);
    position += cur_dir * speed * dt;
    // printf("fish position: %f %f %f\n", position.x, position.y, position.z);
    cur_rot_time += dt;
    Object::update(dt);
}

void FishGroup::render(const ppgso::Shader& shader, ToRender& rs) {
    for (auto& c : childs) {
        c->render(shader, rs);
    }
}

vec3 rotation_from_direction(const vec3& dir) {
    vec3 forward = glm::normalize(dir);
    vec3 up = glm::abs(forward.y) > 0.99f ? vec3(0,0,1) : vec3(0,1,0);

    vec3 right = glm::normalize(glm::cross(up, forward));
    vec3 real_up = glm::cross(forward, right);

    mat3 rot(right, real_up, forward);

    glm::quat q = glm::quat_cast(rot);
    vec3 euler = glm::eulerAngles(q);
    euler.z = 0;

    return euler;
}

/*vec3 rotation_from_direction(const vec3& dir) {
    vec3 forward = glm::normalize(dir);
    vec3 up = vec3(0, 1, 0);

    // if (glm::abs(glm::dot(forward, up)) > 0.99f) {
    //     up = vec3(0, 0, 1);
    // }

    vec3 right = glm::normalize(glm::cross(up, forward));
    up = glm::cross(forward, right);

    mat3 rot(right, up, forward);

    vec3 euler = glm::eulerAngles(glm::quat_cast(rot));
    euler.z = 0;
    return euler;
}*/

void FishGroup::set_camera_position(vec3 pos) {
    cam_pos = pos;
}