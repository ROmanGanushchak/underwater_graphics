#pragma once

#include "ppgso/ppgso.h"
#include "light_source.h"

#include "directional_light.h"
#include <unordered_map>

class LightSystem {
public:
    std::unordered_map<i32, LightSource> light_map;
    LightSystem(){}

    i32 add_light(const LightSource &light);

    void apply(const ppgso::Shader &shader);
};