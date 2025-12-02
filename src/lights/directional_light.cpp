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
    
    apply_generic_shader_info(shader,program,i);
}


void DirectionalLight::set_direction(vec3 dir) { direction=dir; }


void DirectionalLight::render_shadow_map(i32 light_index, void (*render_callback)(const mat4&)) {
    if (!casts_shadows || light_index >= shadow_map.size()) return;
    
    // Orthographic projection for directional light
    float orthoSize = 10.0f;
    float near_plane = 0.2f;
    float far_plane = shadow_far_plane;
    mat4 lightProjection = glm::ortho(-orthoSize, orthoSize, -orthoSize, orthoSize, 
                                      near_plane, far_plane);
    
    // View matrix looking in the light's direction
    vec3 lightPos = -direction * 100.0f;
    mat4 lightView = glm::lookAt(lightPos, vec3(0.0f), vec3(0.0f, 1.0f, 0.0f));
    
    light_space_matrix[light_index] = lightProjection * lightView;
    
    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, 
                          GL_TEXTURE_2D, shadow_map[light_index], 0);
    
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glClear(GL_DEPTH_BUFFER_BIT);
    
    render_callback(light_space_matrix[light_index]);
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}