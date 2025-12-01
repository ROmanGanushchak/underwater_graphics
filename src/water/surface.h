#pragma once
#include "objects/object.h"
#include "mesh/mesh_buffers.h"
#include "shader.h"
#include "types.h"
#include <vector>

const u32 MAX_WAVE_CNT = 16; // from water_surface shader

struct Wave {
    vec2 direction;
    f32 amplitude;
    f32 length;
    f32 speed;
    Wave(f32 amplitude, f32 length, f32 speed, vec2 direction)
        : amplitude(amplitude), length(length), speed(speed), direction(direction) {}
    static void set_uniforms(const std::vector<Wave>&, const ppgso::Shader&);
};

class WaterSurface {
public:
    WaterSurface(std::pair<f32, f32> x, std::pair<f32, f32> y, f32 step);
    void update(f32 t);
    void render(mat4 projection, mat4 view, vec3 camera_pos, u32 sky_box_id, mat4 model=mat4(1));
    void set_waves(std::vector<Wave>);
    void add_wave(Wave);
private:
    std::vector<Wave> waves;
    f32 t;
    MeshBuffers mesh;
    std::vector<vec2> vertices;
    std::vector<u32> indices;
    ppgso::Shader shader;
    bool is_wave_change;
};
