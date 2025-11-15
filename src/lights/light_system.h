#pragma once

#include "ppgso/ppgso.h"
#include "light_source.h"

struct LightSystem {
    private:
        std::vector<LightSource> lights;
    public:
        LightSystem(){
            lights = {};
        }

        void addLight(LightSource light);

        void apply(ppgso::Shader &shader);
};