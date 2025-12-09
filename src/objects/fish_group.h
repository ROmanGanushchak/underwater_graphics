#pragma once
#include <random>
#include "object.h"
#include "types.h"

class FishGroup : public Object {
public:
    FishGroup(u32 count, vec3 size, u32 seed=0);
    void update(f32 dt) override;
    void set_camera_position(vec3 pos);
    void render(const ppgso::Shader& shader, ToRender& rs) override;
private:
    const f32 cam_scare_distance = 10;
    const f32 scare_speed_multiplier = 2;
    std::mt19937 rng;
    vec3 tar_dir;
    vec3 start_dir;
    f32 rotation_time;
    f32 cur_rot_time;
    f32 normal_speed;
    f32 speed;
    std::pair<f32, f32> y_lims;
    vec3 cam_pos;
    bool is_avoiding;
};
