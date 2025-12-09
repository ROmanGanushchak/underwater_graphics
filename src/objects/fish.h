#pragma once
#include <vector>
#include "mesh/renderable.h"
#include "object.h"
#include "mesh/model.h"
#include "mesh/model_mapper.h"
#include "types.h"

struct FishKeyFrame {
    vec3 offset;
    f32 t;
    f32 angle;
    f32 speed;
    FishKeyFrame(vec3 offset, f32 t, f32 angle, f32 speed=1)
        : offset(offset), t(t), angle(angle), speed(speed) {}
};

struct FishAnimation {
    std::vector<FishKeyFrame> kf;
    f64 t;
    f32 last_key_frame_time;
    u32 idx;
    f32 end_t;
    FishAnimation(std::vector<FishKeyFrame> kf, f32 last_key_frame_time)
        : kf(std::move(kf))
        , t(0)
        , last_key_frame_time(last_key_frame_time)
        , idx(0) 
    {
        if (this->kf.size())
            end_t = this->kf.back().t + last_key_frame_time;
        else end_t = 0;
    }
    
    bool is_empty() { return kf.size() == 0; }
    
    void update(f32 dt) {
        t += dt * kf[idx].speed;
        if (t >= end_t) {
            t = fmod(t, end_t);
            idx = 0;
        }
        for (; idx+1 < kf.size() && t >= kf[idx+1].t; idx++);
    }
    
    f32 get(const FishKeyFrame*& cur, const FishKeyFrame*& next) {
        cur = &kf[idx];
        next = &kf[(idx + 1) % kf.size()];
        f32 dt = (idx+1 != kf.size()) ? next->t - cur->t : (f32)(end_t - cur->t);
        return (t - cur->t) / std::max(dt, 1e-5f);
    }
};

class Fish : public Object {
private:
    Model* m;
    FishAnimation anim;
    vec3 orig_position;
public:
    Fish(FishAnimation animation, Object* parent=nullptr) 
        : Object(parent)
        , m(ModelMapper::get("fish/scene.gltf"))
        , anim(std::move(animation))
    {
        Object::update(0);
    }

    void set_position(vec3 pos) {
        position = orig_position = pos;
    }

    void update(f32 dt) override {
        if (!anim.is_empty()) {
            anim.update(dt);
            const FishKeyFrame *cur=nullptr, *next=nullptr;
            f32 t = anim.get(cur, next);
            
            vec3 offset = glm::mix(cur->offset, next->offset, t);
            f32 angle = glm::mix(cur->angle, next->angle, t);
            glm::quat _rotation = glm::angleAxis(angle, vec3(0,0,1));

            position = orig_position + offset;
            rotation = glm::eulerAngles(_rotation);
        }

        Object::update(dt);
    }

    void render(const ppgso::Shader& shader, ToRender& rs) {
        for (auto& mesh : m->meshes) {
            auto it = rs.find({&mesh, &shader});
            if (it != rs.end()) {
                it->second.add_model(model_matrix, false);
            } else {
                auto r = Renderable(&mesh, &shader, 512);
                r.add_model(model_matrix, false);
                rs[{&mesh, &shader}] = std::move(r);
            }
        }
    }
};
