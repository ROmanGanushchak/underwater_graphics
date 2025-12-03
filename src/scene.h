#pragma once
#include "shader.h"

#include <shaders/axis_frag_glsl.h>
#include <shaders/axis_vert_glsl.h>
#include <shaders/first_uv_frag_glsl.h>
#include <shaders/first_uv_vert_glsl.h>
#include <shaders/batch_vert_glsl.h>

#include "camera/camera.h"
#include "terrain/terrain.h"
#include "mesh/renderable.h"
#include "objects/axis.h"
#include "objects/cyclop.h"
#include "objects/sky_box.h"
#include "water/surface.h"
#include "lights/light_system.h"
#include "types.h"

#include "objects/mushtree.h"
#include "objects/fish.h"
#include "objects/fish_group.h"

class Scene {
public:
    Scene();
    void update(Camera& camera, f32 dt);
    void render(const Camera& camera);
private:
    ppgso::Shader axis_shader = {axis_vert_glsl, axis_frag_glsl};
    ppgso::Shader backpack_shader = {first_uv_vert_glsl, first_uv_frag_glsl};
    ppgso::Shader batch_shader = {batch_vert_glsl, first_uv_frag_glsl};
    std::vector<Cyclop> cyclops;
    TerrainMesh terrain;
    Axis axis;
    SkyBox skybox;
    ToRender rs;
    i32 cam_light_index;
    LightSystem light_system;
    Mesh bump_test;
    WaterSurface wsurface;
    MushTree tree;
    Fish fish;
    FishGroup fish_group;
};