#pragma once
#include "glm/gtc/quaternion.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtx/spline.hpp>
#include <glm/gtx/quaternion.hpp>
#include <cassert>
#include <vector>
#include <algorithm>
#include "camera.h"
#include "../types.h"
#include <glm/glm.hpp>
#include <glm/common.hpp>

struct KeyFrame {
    vec3 pos;
    vec3 tar;
    f32 t;
    KeyFrame(f32 t, vec3 pos, vec3 tar) 
        : pos(pos), tar(tar), t(t) {} 
};

class AnimatedCamera : public Camera {
private:
    std::vector<KeyFrame> frames;
    f64 t;
    u32 current_frame;
public:
    AnimatedCamera(std::vector<KeyFrame> frames) : t(0), current_frame(0) {
        sort(frames.begin(), frames.end(), [](const auto& a, const auto &b) {
            return a.t < b.t;
        });
        assert(frames.at(0).t >= 0);
        this->frames = std::move(frames);
    }

    void update(f32 dt) override {
        t += dt;
        while (current_frame+1 < frames.size() && t > frames[current_frame+1].t)
            current_frame++;
        if (current_frame+1 >= frames.size()) {
            Camera::update(dt);
            return;
        }
        assert(current_frame >= 0 && current_frame <= frames.size());

        auto &prev = frames[glm::max((i32)current_frame-1, 0)],
            &a = frames[current_frame], 
            &b = frames[glm::min(current_frame+1, (u32)frames.size()-1)],
            &next = frames[glm::min(current_frame+2, (u32)frames.size()-1)];

        // position
        f32 _t = (t - a.t) / (b.t - a.t);
        _t = glm::clamp(_t, 0.0f, 1.0f);
        vec3 pos = glm::catmullRom(prev.pos, a.pos, b.pos, next.pos, _t);

        // direction
        f32 s = _t * _t * (3 - 2 * _t);
        vec3 dirA = glm::normalize(a.tar - a.pos);
        vec3 dirB = glm::normalize(b.tar - b.pos);
        glm::quat q = glm::rotation(dirA, dirB);
        glm::quat qInterp = glm::slerp(glm::quat(1,0,0,0), q, s);
        vec3 dir = qInterp * dirA;

        this->position = pos;
        this->front = glm::normalize(dir);
        Camera::update(dt);
    }
};
