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
        glUniform3f(dirLoc, direction.x, direction.y, direction.z);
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
    
    apply_generic_shader_info(shader,program,i);
}

void SpotLight::set_direction(vec3 dir) { direction = glm::normalize(dir); }


void SpotLight::render_shadow_map(i32 light_index, void (*render_callback)(const mat4&)) {
    if (!casts_shadows || light_index >= shadow_map.size()) return;

    // Perspective projection matching spotlight cone
    float near_plane = 0.1f;
    float far_plane = shadow_far_plane;
    
    // Calculate FOV from outer cutoff angle
    float cutoff_degrees = glm::degrees(acos(cutoff));
    float fov = cutoff_degrees * 2.0f * 1.1f; // Add margin
    
    mat4 lightProjection = glm::perspective(glm::radians(fov), 1.0f, 
                                            near_plane, far_plane);
    
    vec3 target = position + direction;
    mat4 lightView = glm::lookAt(position, target, vec3(0.0f, 1.0f, 0.0f));
    
    light_space_matrix[light_index] = lightProjection * lightView;
    
    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, 
                          GL_TEXTURE_2D, shadow_map[light_index], 0);
    
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        // Log error - framebuffer is not complete
        return;
    }

    glClear(GL_DEPTH_BUFFER_BIT);
    
    render_callback(light_space_matrix[light_index]);
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}