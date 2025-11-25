#include "directional_light.h"
#include <cmath>

void DirectionalLight::emit(const ppgso::Shader &shader, GLuint program, i32 i) {
    std::string posName = "lightPos[" + std::to_string(i) + "]";
    std::string typeName = "lightType[" + std::to_string(i) + "]";
    GLint typeLoc = glGetUniformLocation(program, typeName.c_str());
    if(typeLoc != -1) {
       glUniform1i(typeLoc, 1); // 1 For directional light
    }


    std::string dirName = "lightSourceDir[" + std::to_string(i) + "]";
    GLint dirLoc = glGetUniformLocation(program, dirName.c_str());
    if(dirLoc != -1) {
        glUniform3f(dirLoc, direction.x, direction.y, direction.z);
    } else {
        std::cout << "WARNING: Could not find uniform " << dirName << std::endl;
    }
    
    applyGenericShaderInfo(shader,program,i);
}


void DirectionalLight::set_direction(vec3 dir){
    direction=dir;
}