#include "light_source.h"

void LightSource::emit(const ppgso::Shader &shader, GLuint program, i32 i) {

    shader.setUniform("lightColor[" + std::to_string(i) + "]", vec3{color.r, color.g, color.b});
    shader.setUniform("lightStrength[" + std::to_string(i) + "]", strength);
    shader.setUniform("lightDistance[" + std::to_string(i) + "]", distance);
    
    apply_generic_shader_info(shader,program,i);
}


void LightSource::apply_generic_shader_info(const ppgso::Shader &shader, GLuint program, i32 i) {

    shader.setUniform("lightColor[" + std::to_string(i) + "]", vec3{color.r, color.g, color.b});
    shader.setUniform("lightStrength[" + std::to_string(i) + "]", strength);
    shader.setUniform("lightDistance[" + std::to_string(i) + "]", distance);

    apply_shadow_info(shader, program, i);
}


void LightSource::apply_shadow_info(const ppgso::Shader &shader, GLuint program, i32 i) {
    
    shader.setUniform("castsShadows[" + std::to_string(i) + "]", casts_shadows ? 1 : 0);

    if (!casts_shadows) return;

    std::string matrixName = "lightSpaceMatrix[" + std::to_string(i) + "]";
    GLint matrixLoc = glGetUniformLocation(program, matrixName.c_str());
    if(matrixLoc != -1) {
        glUniformMatrix4fv(matrixLoc, 1, GL_FALSE, &light_space_matrix[i][0][0]);
    }
    
    std::string shadowMapName = "shadowMap[" + std::to_string(i) + "]";
    GLint shadowMapLoc = glGetUniformLocation(program, shadowMapName.c_str());
    if(shadowMapLoc != -1) {
        glActiveTexture(GL_TEXTURE10 + i);
        glBindTexture(GL_TEXTURE_2D, shadow_map[i]);
        glUniform1i(shadowMapLoc, 10 + i);
    }
}

void LightSource::init_shadow_map(i32 num_lights) {
    shadow_map.resize(num_lights);
    light_space_matrix.resize(num_lights);

    glGenFramebuffers(1, &depthMapFBO);

    for(i32 i = 0; i < num_lights; i++) {
        glGenTextures(1, &shadow_map[i]);
        glBindTexture(GL_TEXTURE_2D, shadow_map[i]);
        
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
                    SHADOW_WIDTH, SHADOW_HEIGHT, 0,
                    GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        
        float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    }
}

void LightSource::render_shadow_map(i32 light_index, void (*render_callback)(const mat4&)) {
    // We don't do shadows for the point lights
}

void LightSource::cleanup_shadow_map() {
    if(depthMapFBO != 0) {
        glDeleteFramebuffers(1, &depthMapFBO);
        depthMapFBO = 0;
    }
    for(auto& tex : shadow_map) {
        if(tex != 0) {
            glDeleteTextures(1, &tex);
        }
    }
    shadow_map.clear();
    light_space_matrix.clear();
}