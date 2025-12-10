#pragma once

#include "particle.h"
#include "collision_plane.h"

#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <random>
#include <chrono>


class ParticleSystem {
private:
    std::string particle_model_name;
    f32 particle_lifetime;
    vec3 start_point;
    vec3 direction;
    f32 spread_radius;
    f32 start_velocity;
    
    f32 spawn_interval = 1.5f;
    f32 time_elapsed = 0.0f;
    
    std::vector<std::unique_ptr<Particle>> active_particles;
    
    std::vector<CollisionPlane> collider_vec;
public:
    ParticleSystem(const std::string& model_name, vec3 start, vec3 dir, f32 spread, f32 lifetime, f32 vel_start)
        : particle_model_name(model_name),
        particle_lifetime(lifetime),
        start_point(start),
        direction(glm::normalize(dir)),
        spread_radius(spread),
        start_velocity(vel_start)
    {
        srand(static_cast<u32>(time(nullptr)));
    }


    void createParticle() {
        active_particles.push_back(std::make_unique<Particle>(particle_model_name, particle_lifetime));

        auto& p = *active_particles.back();
        p.position = start_point;

        vec3 target_dir = randomize_direction(direction);

        p.speed = target_dir * start_velocity;

        p.update(0);
    }

    
    void update(f32 dt) {
        time_elapsed += dt;
        if (time_elapsed >= spawn_interval) {
            for(i32 i = 0; i<2; i++){
                createParticle();
            }
            time_elapsed -= spawn_interval;
        }

        for (size_t i = 0; i < active_particles.size(); ) {
            auto& p = active_particles[i];
            if (p->remaining_lifetime <= 0) {
                std::swap(p, active_particles.back());
                active_particles.pop_back();
            } else {
                p->update(dt);
                i++;
            }
        }

        for (auto& p : active_particles) {
            for (const auto& pl : collider_vec) {
                if (!aabb_overlap_sphere(pl.aabb, p->position, p->radius)) continue;

                glm::vec3 contactPoint, contactNormal;
                float penetration;
                if (sphere_plane_pan_col(pl, p->position, p->radius, contactPoint, contactNormal, penetration)) {
                    resolve_sphere_particle_col(p->position, p->speed, p->radius, contactNormal, penetration, pl.restitution);
                }
            }
        }

    }

    void render(const ppgso::Shader& shader, ToRender& rs) {
        for (auto& p : active_particles) {
            p->render(shader, rs);
        }
    }


    f32 randFloat() {
        return (static_cast<f32>(rand()) / RAND_MAX) * 2.0f - 1.0f;
    }

    vec3 randomize_direction(const vec3& v) {
        f32 angle = ((static_cast<f32>(rand()) / RAND_MAX) - 0.5f) * 2.0f * glm::radians(spread_radius);

        vec3 axis = glm::normalize(glm::cross(v, vec3(randFloat(), randFloat(), randFloat())));
        if (glm::length(axis) < 0.001f) axis = vec3(0, 1, 0);

        return glm::rotate(v, angle, axis);
    }


    void add_collision_plane (const CollisionPlane& pl) { collider_vec.push_back(pl); }


    void resolve_sphere_particle_col(vec3& pos, vec3& vel, f32 radius, const vec3& contact_normal, f32 penetration, f32 restitution) {
        pos += contact_normal * (penetration + 1e-4f);

        f32 vn = glm::dot(vel, contact_normal);
        if (vn < 0.0f) {
            vel = vel - (1.0f + restitution) * vn * contact_normal;
        }

        if (glm::dot(vel, vel) < 1e-6f) vel = vec3(0.0f);
    }
};