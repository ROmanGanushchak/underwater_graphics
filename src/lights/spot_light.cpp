#include "spot_light.h"
#include <cmath>

void SpotLight::emit(const ppgso::Shader &shader, GLuint program, i32 i) {

    std::string typeName = "lightType[" + std::to_string(i) + "]";
    GLint typeLoc = glGetUniformLocation(program, typeName.c_str());
    if(typeLoc != -1) {
       glUniform1i(typeLoc, 2); // 2 For spot light
    }



    std::string posName = "lightPos[" + std::to_string(i) + "]";
    GLint posLoc = glGetUniformLocation(program, posName.c_str());
    if(posLoc != -1) {
        glUniform3f(posLoc, position.x, position.y, position.z);
    } else {
        std::cout << "WARNING: Could not find uniform " << posName << std::endl;
    }

    std::string dirName = "lightSourceDir[" + std::to_string(i) + "]";
    GLint dirLoc = glGetUniformLocation(program, dirName.c_str());
    if(dirLoc != -1) {
        glUniform3f(dirLoc, -direction.x, -direction.y, -direction.z);
    } else {
        std::cout << "WARNING: Could not find uniform " << dirName << std::endl;
    }

    std::string innerCutoffName = "spotInnerCutoff[" + std::to_string(i) + "]";
    GLint innerCutoffLoc = glGetUniformLocation(program, innerCutoffName.c_str());
    if(innerCutoffLoc != -1) {
        glUniform1f(innerCutoffLoc, cos(cutoff * 0.8f));
    } else {
        std::cout << "WARNING: Could not find uniform " << innerCutoffName << std::endl;
    }
    
    std::string outerCutoffName = "spotOuterCutoff[" + std::to_string(i) + "]";
    GLint outerCutoffLoc = glGetUniformLocation(program, outerCutoffName.c_str());
    if(outerCutoffLoc != -1) {
        glUniform1f(outerCutoffLoc, cos(cutoff));
    } else {
        std::cout << "WARNING: Could not find uniform " << outerCutoffName << std::endl;
    }
    
    applyGenericShaderInfo(shader,program,i);
}

void SpotLight::set_direction(vec3 dir) {direction = dir;}