#pragma once

#include "particle.h"


class ParticleSystem {
private:
    std::string particle_model_name;
    f32 particle_lifetime;
    vec3 start_point;
    vec3 direction;
    f32 angle_spread;
    f32 start_velocity;

    f32 spawn_interval = 0.5f;
    f32 time_elapsed = 0.0f;

    std::vector<Particle> active_particles;
public:
    ParticleSystem(const std::string& model_name, vec3 start, vec3 dir, f32 spread_angle, f32 lifetime, f32 vel_start)
        : particle_model_name(model_name),
        particle_lifetime(lifetime),
        start_point(start),
        direction(glm::normalize(dir)),
        angle_spread(spread_angle),
        start_velocity(vel_start)
    {}


    void createParticle() {
        auto p = Particle(particle_model_name, particle_lifetime);
        p.position = start_point;

        active_particles.emplace_back(std::move(p));
        printf("created particle\n");
    }

    
    void update(f32 dt) {
        printf("updating\n");
        time_elapsed += dt;
        if (time_elapsed >= spawn_interval) {
            createParticle();
            time_elapsed -= spawn_interval;
        }
        for (auto& p : active_particles) {
            p.position += start_velocity * dt * direction;
        }
    }

    void render(const ppgso::Shader& shader, ToRender& rs) {
        for (auto& p : active_particles) {
            p.render(shader, rs);
        }
    }
};