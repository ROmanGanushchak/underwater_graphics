#pragma once

#include "../types.h"
#include "ppgso/ppgso.h"


class LightSource {
private:
    f32 distance;
    f32 strength;
    
protected:
    const u32 SHADOW_WIDTH = 4096;
    const u32 SHADOW_HEIGHT = 4096;
    f32 shadow_far_plane = 500.0f;
    
public:
    vec3 position;
    vec3 color;
    i32 casts_shadows = 1;
    
    std::vector<GLuint> shadow_map;
    std::vector<mat4> light_space_matrix;
    GLuint depthMapFBO;

    LightSource(vec3 pos, vec3 col, f32 str, f32 dist)
        : position(pos), color(col), strength(str), distance(dist) {}
        
    virtual ~LightSource() = default;

    void apply_generic_shader_info(const ppgso::Shader &shader, GLuint program, i32 i);
    void apply_shadow_info(const ppgso::Shader &shader, GLuint program, i32 i);
    
    virtual void emit(const ppgso::Shader &shader, GLuint program, i32 i);

    void init_shadow_map(i32 num_lights);
    virtual void render_shadow_map(i32 light_index, void (*render_callback)(const mat4&));
    void cleanup_shadow_map();

    virtual void set_direction(vec3 dir) {};
    virtual vec3 get_direction() {};

    void togget_shadow_cast() { casts_shadows = !casts_shadows; }
};