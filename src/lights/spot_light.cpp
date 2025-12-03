#include "spot_light.h"
#include <cmath>

void SpotLight::emit(const ppgso::Shader &shader, GLuint program, i32 i) {

    shader.setUniform("lightType[" + std::to_string(i) + "]", 2); // 2 for spot light
    
    shader.setUniform("lightPos[" + std::to_string(i) + "]", vec3{position.x, position.y, position.z});
    shader.setUniform("lightSourceDir[" + std::to_string(i) + "]", vec3{direction.x, direction.y, direction.z});
    shader.setUniform("spotInnerCutoff[" + std::to_string(i) + "]", cos(cutoff * 0.8f));
    shader.setUniform("spotOuterCutoff[" + std::to_string(i) + "]", cos(cutoff));
    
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