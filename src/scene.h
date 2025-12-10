#pragma once
#include "shader.h"

#include <shaders/axis_frag_glsl.h>
#include <shaders/axis_vert_glsl.h>
#include <shaders/first_uv_frag_glsl.h>
#include <shaders/first_uv_vert_glsl.h>
#include <shaders/batch_vert_glsl.h>
#include <shaders/depth_frag_glsl.h>
#include <shaders/depth_vert_glsl.h>
#include <shaders/post_shader_vert_glsl.h>
#include <shaders/post_shader_frag_glsl.h>

#include "camera/camera.h"
#include "terrain/terrain.h"
#include "mesh/renderable.h"
#include "objects/axis.h"
#include "objects/cyclop.h"
#include "objects/sky_box.h"
#include "water/surface.h"
#include "lights/light_system.h"
#include "particles/particle_system.h"
#include "types.h"

#include "objects/geyser.h"
#include "objects/mushtree.h"
#include "objects/fish.h"
#include "objects/fish_group.h"

class Scene {
public:
    Scene();
    void update(Camera& camera, f32 dt);
    void render(const Camera& camera);

    static void static_render_depth_callback(const mat4& lightSpaceMatrix) {
        if (s_current_scene) {
            s_current_scene->render_depth_pass(lightSpaceMatrix);
        }
    }

private:
    static Scene* s_current_scene;
    void render_depth_pass(const mat4& lightSpaceMatrix);
    ppgso::Shader axis_shader = {axis_vert_glsl, axis_frag_glsl};
    ppgso::Shader backpack_shader = {first_uv_vert_glsl, first_uv_frag_glsl};
    ppgso::Shader batch_shader = {batch_vert_glsl, first_uv_frag_glsl};
    ppgso::Shader depth_shader = {depth_vert_glsl, depth_frag_glsl};
    ppgso::Shader post_shader = {post_shader_vert_glsl, post_shader_frag_glsl};
    std::vector<Cyclop> cyclops;
    TerrainMesh terrain;
    Axis axis;
    SkyBox skybox;
    ToRender rs;
    i32 cam_light_index = -1;
    LightSystem light_system;
    Mesh bump_test;
    WaterSurface wsurface;
    MushTree tree;
    FishGroup fish_group;
    Mesh bump_test1;
    Mesh bump_test2;
    
    vec3 geyser_pos = vec3{-10.0f, -10.0f, 0.0f};
    Geyser geyser{geyser_pos};
    ParticleSystem particle_test = ParticleSystem{"test_blender_sphere/sphere.glb", geyser_pos, vec3{0.0f, 1.0f, 0.0f}, 20.0f, 50.0f, 35.0f};;
};