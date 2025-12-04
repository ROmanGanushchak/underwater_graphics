#include "particle.h"


f32 mass = 0.95f;
f32 ro = 1000.0f;
f32 volume = 0.001f;

f32 terminal_vel = -20.0f;
f32 drag_coef = 0.5f;
f32 water_level = 0.07f;

void Particle::update(f32 dt) {
    remaining_lifetime -= dt;

    f32 f_g = mass * grav;

    f32 f_archimedes = (position.y <= water_level) * (ro * -grav * volume);

    f32 f_drag = (position.y <= water_level) * -drag_coef * speed.y * abs(speed.y);

    f32 accel_y = (f_g + f_archimedes + f_drag) / mass;

    speed.y += accel_y * dt;

    if (speed.y < terminal_vel) speed.y = terminal_vel;
    if (speed.y > -terminal_vel)  speed.y = -terminal_vel;

    speed.x *= 0.99f;
    speed.z *= 0.99f;

    position += speed * dt;

    Object::update(dt);
}

void Particle::render(const ppgso::Shader& shader,ToRender& rs) {
    for (auto& mesh : m->meshes) {
        auto it = rs.find({&mesh, &shader});
        if (it != rs.end()) {
            it->second->add_model(model_matrix, false);
        } else {
            auto r = std::make_unique<Renderable>(&mesh, &shader, 512);
            r->add_model(model_matrix);
            rs[{&mesh, &shader}] = std::move(r);
        }
    }
}