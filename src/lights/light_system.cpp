#include "light_system.h"
#include "light_source.h"

#include <iostream>

void LightSystem::addLight(LightSource light) {
    lights.push_back(light);
}

void LightSystem::apply(ppgso::Shader &shader) {
    GLuint program = shader.getProgram();
    glUseProgram(program);
    
    GLint numLightsLoc = glGetUniformLocation(program, "numLights");
    if(numLightsLoc != -1) {
        glUniform1i(numLightsLoc, (int)lights.size());
    } else {
        std::cout << "WARNING: Could not find uniform numLights" << std::endl;
    }
    
    for(i32 i = 0; i < lights.size(); ++i) {
        lights[i].emit(shader, program, i);
    }
}