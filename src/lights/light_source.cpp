#include "light_source.h"

void LightSource::emit(const ppgso::Shader &shader, GLuint program, i32 i) {

    std::string typeName = "lightType[" + std::to_string(i) + "]";
    GLint typeLoc = glGetUniformLocation(program, typeName.c_str());
    if(typeLoc != -1) {
        glUniform1i(typeLoc, 0); // 0 For no direction
    }
        
    std::string posName = "lightPos[" + std::to_string(i) + "]";
    GLint posLoc = glGetUniformLocation(program, posName.c_str());
    if(posLoc != -1) {
        glUniform3f(posLoc, position.x, position.y, position.z);
    } else {
        std::cout << "WARNING: Could not find uniform " << posName << std::endl;
    }
    
    applyGenericShaderInfo(shader,program,i);
}


void LightSource::applyGenericShaderInfo(const ppgso::Shader &shader, GLuint program, i32 i) {
    std::string colorName = "lightColor[" + std::to_string(i) + "]";
    GLint colorLoc = glGetUniformLocation(program, colorName.c_str());
    if(colorLoc != -1) {
        glUniform3f(colorLoc, color.r, color.g, color.b);
    } else {
        std::cout << "WARNING: Could not find uniform " << colorName << std::endl;
    }
    
    std::string strengthName = "lightStrength[" + std::to_string(i) + "]";
    GLint strengthLoc = glGetUniformLocation(program, strengthName.c_str());
    if(strengthLoc != -1) {
        glUniform1f(strengthLoc, strength);
    } else {
        std::cout << "WARNING: Could not find uniform " << strengthName << std::endl;
    }
    
    std::string distName = "lightDistance[" + std::to_string(i) + "]";
    GLint distLoc = glGetUniformLocation(program, distName.c_str());
    if(distLoc != -1) {
        glUniform1f(distLoc, distance);
    } else {
        std::cout << "WARNING: Could not find uniform " << distName << std::endl;
    }
}

