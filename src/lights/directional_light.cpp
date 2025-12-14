#include "directional_light.h"
#include <cmath>

void DirectionalLight::emit(const ppgso::Shader &shader, GLuint program, i32 i) {
   
    shader.setUniform("lightType[" + std::to_string(i) + "]", 1); // 1 for directional light

    shader.setUniform("lightSourceDir[" + std::to_string(i) + "]", vec3{direction.x, direction.y, direction.z});
    
    apply_generic_shader_info(shader,program,i);
}


void DirectionalLight::set_direction(vec3 dir) { direction=dir; }


vec3 DirectionalLight::get_direction() { return direction; }


void DirectionalLight::render_shadow_map(i32 light_index, void (*render_callback)(const mat4&)) {
    if (!casts_shadows || light_index >= shadow_map.size()) return;
    
    vec3 sceneCenter = vec3(0.0f);
    f32 ortho_size = 2000.0f;
    f32 near_plane = 0.1f;
    f32 far_plane = shadow_far_plane;
    
    mat4 lightProjection = glm::ortho(-ortho_size, ortho_size, -ortho_size, ortho_size, 
                                      near_plane, far_plane);
    
    vec3 lightPos = sceneCenter - direction * (far_plane * 0.5f);
    
    mat4 lightView = glm::lookAt(lightPos, sceneCenter, vec3(0.0f, 1.0f, 0.0f));
    light_space_matrix[light_index] = lightProjection * lightView;
    
    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    
    
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, 
                          GL_TEXTURE_2D, shadow_map[light_index], 0);
    
    
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);

    glClear(GL_DEPTH_BUFFER_BIT);
    
    render_callback(light_space_matrix[light_index]);
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}