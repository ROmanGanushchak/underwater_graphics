#pragma once

#include "light_source.h"

class DirectionalLight: public LightSource {
public:
    vec3 direction;
    DirectionalLight(vec3 pos, vec3 col, vec3 dir, f32 str, f32 dist)
        : direction(glm::normalize(dir)),
        LightSource(pos, col, str, dist) {}

    void emit(const ppgso::Shader &shader, GLuint program, i32 i) override;
    void render_shadow_map(i32 light_index, void (*render_callback)(const mat4&)) override;
    void set_direction(vec3 dir) override;
    vec3 get_direction() override;
};
