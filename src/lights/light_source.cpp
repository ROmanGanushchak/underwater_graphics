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
    
    apply_generic_shader_info(shader,program,i);
}


void LightSource::apply_generic_shader_info(const ppgso::Shader &shader, GLuint program, i32 i) {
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


    apply_shadow_info(shader, program, i);
}


void LightSource::apply_shadow_info(const ppgso::Shader &shader, GLuint program, i32 i) {
    std::string castsShadowsName = "castsShadows[" + std::to_string(i) + "]";
    GLint castsLoc = glGetUniformLocation(program, castsShadowsName.c_str());
    if(castsLoc != -1) {
        glUniform1i(castsLoc, casts_shadows ? 1 : 0);
    } else {
        std::cout << "WARNING: Could not find uniform " << castsShadowsName << std::endl;
    }

    if (!casts_shadows) return;

    std::string matrixName = "lightSpaceMatrix[" + std::to_string(i) + "]";
    GLint matrixLoc = glGetUniformLocation(program, matrixName.c_str());
    if(matrixLoc != -1) {
        glUniformMatrix4fv(matrixLoc, 1, GL_FALSE, &light_space_matrix[i][0][0]);
    } else {
        std::cout << "WARNING: Could not find uniform " << matrixName << std::endl;
    }
    
    std::string shadowMapName = "shadowMap[" + std::to_string(i) + "]";
    GLint shadowMapLoc = glGetUniformLocation(program, shadowMapName.c_str());
    if(shadowMapLoc != -1) {
        glActiveTexture(GL_TEXTURE10 + i);
        glBindTexture(GL_TEXTURE_CUBE_MAP, shadow_map[i]);
        glUniform1i(shadowMapLoc, 10 + i);
    }
}


void LightSource::init_shadow_map(i32 num_lights) {
    shadow_map.resize(num_lights);
    light_space_matrix.resize(num_lights);
    
    glGenFramebuffers(1, &depthMapFBO);
    
    for(i32 i = 0; i < num_lights; i++) {
        glGenTextures(1, &shadow_map[i]);
        glBindTexture(GL_TEXTURE_CUBE_MAP, shadow_map[i]);  // Changed to CUBE_MAP
        
        // Create 6 faces
        for(GLuint face = 0; face < 6; face++) {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, GL_DEPTH_COMPONENT,
                        SHADOW_WIDTH, SHADOW_HEIGHT, 0, 
                        GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
        }
        
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    }
}

void LightSource::render_shadow_map(i32 light_index, void (*render_callback)(const mat4&)) {
    if (!casts_shadows || light_index >= shadow_map.size()) return;
    
    f32 near_plane = 0.1f;
    f32 far_plane = shadow_far_plane;
    mat4 lightProjection = glm::perspective(glm::radians(90.0f), 1.0f, 
                                           near_plane, far_plane);
    
    // 6 view directions for cube map faces
    vec3 directions[6] = {
        vec3( 1.0f,  0.0f,  0.0f),  // +X
        vec3(-1.0f,  0.0f,  0.0f),  // -X
        vec3( 0.0f,  1.0f,  0.0f),  // +Y
        vec3( 0.0f, -1.0f,  0.0f),  // -Y
        vec3( 0.0f,  0.0f,  1.0f),  // +Z
        vec3( 0.0f,  0.0f, -1.0f)   // -Z
    };
    
    vec3 ups[6] = {
        vec3(0.0f, -1.0f,  0.0f),
        vec3(0.0f, -1.0f,  0.0f),
        vec3(0.0f,  0.0f,  1.0f),
        vec3(0.0f,  0.0f, -1.0f),
        vec3(0.0f, -1.0f,  0.0f),
        vec3(0.0f, -1.0f,  0.0f)
    };
    
    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    
    // Render each cube face
    for(i32 face = 0; face < 6; face++) {
        mat4 lightView = glm::lookAt(position, position + directions[face], ups[face]);
        mat4 lightSpaceMatrix = lightProjection * lightView;
        
        // Attach this face to framebuffer
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_TEXTURE_CUBE_MAP_POSITIVE_X + face,
                              shadow_map[light_index], 0);
        
        glClear(GL_DEPTH_BUFFER_BIT);
        render_callback(lightSpaceMatrix);
    }
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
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