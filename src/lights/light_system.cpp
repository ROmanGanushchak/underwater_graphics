#include "light_system.h"
#include "light_source.h"
#include "directional_light.h"

#include <iostream>
#include <unordered_map>

i32 LightSystem::add_light(LightSource* light) {
    i32 index = 0;

    while(light_map.find(index)!=light_map.end()){index++;}
    light_map.emplace(index, light);
    
    for (auto& [index, light] : light_map) {
        light->init_shadow_map(light_map.size());
    }

    return index;
}


// For the love of god, please reset viewport after shadow rendering
void LightSystem::render_shadow_maps(void (*render_callback)(const mat4&)) {
    for (auto& [index, light] : light_map) {
        if(light->casts_shadows) {
            light->render_shadow_map(index, render_callback);
        }
    }
}


void LightSystem::apply(const ppgso::Shader &shader) {
    GLuint program = shader.getProgram();
    glUseProgram(program);
    
    GLint numLightsLoc = glGetUniformLocation(program, "numLights");
    if(numLightsLoc != -1) {
        glUniform1i(numLightsLoc, (i32)light_map.size());
    } else {
        std::cout << "WARNING: Could not find uniform numLights" << std::endl;
    }

    for (auto& [index, light] : light_map) {
        light->emit(shader, program, index);
    }
}