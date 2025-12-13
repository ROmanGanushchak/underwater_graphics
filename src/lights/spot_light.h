#pragma once

#include <math.h>
#include "light_source.h"

class SpotLight: public LightSource {
public:
    vec3 direction;
    f32 cutoff;
    SpotLight(vec3 pos, vec3 col, vec3 dir, f32 str, f32 dist, f32 angle)
        : direction(glm::normalize(dir)),
        cutoff(angle * (M_PI/180.f)),   // Angle is to be sent in Euler degrees, gets converted to radians
        LightSource(pos, col, str, dist) {}


    void emit(const ppgso::Shader &shader, GLuint program, i32 i) override;
    void render_shadow_map(i32 light_index, void (*render_callback)(const mat4&)) override;
    void set_direction(vec3 dir) override;
    vec3 get_direction() override;
};
