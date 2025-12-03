#pragma once
#include <random>
#include "object.h"
#include "types.h"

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
