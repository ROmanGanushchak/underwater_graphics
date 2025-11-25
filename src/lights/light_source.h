#pragma once

#include "../types.h"
#include "ppgso/ppgso.h"


class LightSource {
private:
    f32 distance;
    f32 strength;
public:
    vec3 position;
    vec3 color;
    LightSource(vec3 pos, vec3 col, f32 str, f32 dist)
        : position(pos), color(col), strength(str), distance(dist) {}
        
    virtual ~LightSource() = default;

    void applyGenericShaderInfo(const ppgso::Shader &shader, GLuint program, i32 i);
    
    virtual void emit(const ppgso::Shader &shader, GLuint program, i32 i);

    virtual void set_direction(vec3 dir) {};
};