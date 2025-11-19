#include "light_system.h"
#include "light_source.h"
#include "directional_light.h"

#include <iostream>
#include <unordered_map>

i32 LightSystem::add_light(const LightSource &light) {
    i32 index = 0;
    while(light_map.find(index)!=light_map.end()){index++;}
    light_map.emplace(index, light);
    return index;
}

void LightSystem::apply(const ppgso::Shader &shader) {
    GLuint program = shader.getProgram();
    glUseProgram(program);
    
    GLint numLightsLoc = glGetUniformLocation(program, "numLights");
    if(numLightsLoc != -1) {
        glUniform1i(numLightsLoc, (int)light_map.size());
    } else {
        std::cout << "WARNING: Could not find uniform numLights" << std::endl;
    }
    
    for (auto& [index, light] : light_map) {
        light.emit(shader, program, index);
    }
}