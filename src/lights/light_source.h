#pragma once

#include "../types.h"
#include "ppgso/ppgso.h"


struct LightSource {
    private:
        f32 distance;
        f32 strength;
    public:
        vec3 position;
        vec3 color;
        LightSource(vec3 pos, vec3 col, f32 str, f32 dist)
            : position(pos), color(col), strength(str), distance(dist) {}

        void emit(ppgso::Shader &shader, GLuint program, i32 i);
};