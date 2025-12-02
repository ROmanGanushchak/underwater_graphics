#pragma once

#include "ppgso/ppgso.h"
#include "light_source.h"

#include "directional_light.h"
#include <unordered_map>

class LightSystem {
public:
    std::unordered_map<i32, LightSource*> light_map;
    LightSystem(){}

    i32 add_light(LightSource* light);

    void render_shadow_maps(void (*render_callback)(const mat4&));
    void apply(const ppgso::Shader &shader);
};