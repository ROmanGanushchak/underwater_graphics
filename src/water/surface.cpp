#include <shaders/water_surface_vert_glsl.h>
#include <shaders/water_surface_frag_glsl.h>
#include <vector>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/norm.hpp>
#include <glm/gtx/vector_angle.hpp>
#include "mesh/mesh_buffers.h"
#include "shader.h"
#include "types.h"
#include "surface.h"

const std::vector<AttribLayout> layout = {
    {0, 2, GL_FLOAT, GL_FALSE, sizeof(vec2), 0},
};

std::pair<std::vector<vec2>, std::vector<u32>> get_surface(std::pair<f32, f32> x, std::pair<f32, f32> y, f32 step);

WaterSurface::WaterSurface(std::pair<f32, f32> x, std::pair<f32, f32> y, f32 step)
    : mesh(0, 0, 0) 
    , shader(water_surface_vert_glsl, water_surface_frag_glsl)
    , is_wave_change(true)
    , t(0)
{
    auto res = get_surface(x, y, step);
    this->vertices = std::move(res.first);
    this->indices = std::move(res.second);
    mesh = MeshBuffers::create(
        vertices.data(), 
        vertices.size()*sizeof(vertices[0]), 
        indices.data(), 
        indices.size()*sizeof(indices[0]), 
        layout
    );
}

void WaterSurface::update(f32 t) {
    this->t = t;
}

void WaterSurface::render(mat4 projection, mat4 view, vec3 camera_pos, u32 sky_box_id, mat4 model) {
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, sky_box_id);
    
    shader.use();
    shader.setUniform("model", model);
    shader.setUniform("projection", projection);
    shader.setUniform("view", view);
    shader.setUniform("time", t);
    shader.setUniform("cameraPos", camera_pos);
    shader.setUniform("skyBox", 0);
    shader.setUniform("deepColor", vec3(0.0f, 0.10f, 0.25f));
    shader.setUniform("shallowColor", vec3(0.0f, 0.45f, 0.70f));
    if (is_wave_change) {
        Wave::set_uniforms(waves, shader);
        is_wave_change = false;
    }

    mesh.bind();
    glDrawElements(GL_TRIANGLES, (u32)indices.size(), GL_UNSIGNED_INT, 0);    
    mesh.unbind();
}

void Wave::set_uniforms(const std::vector<Wave>& waves, const ppgso::Shader& shader) {
    const u32 n = waves.size();
    f32 vals[2*n];
    shader.setUniform("numWaves", (i32)n);
    
    for (u32 i=0; i<n; i++)
        vals[i] = waves[i].amplitude;
    GLint loc = glGetUniformLocation(shader.getProgram(), "amplitude");
    glUniform1fv(loc, n, vals);

    for (u32 i=0; i<n; i++) {
        vals[2*i] = waves[i].direction.x;
        vals[2*i+1] = waves[i].direction.y;
    }
    loc = glGetUniformLocation(shader.getProgram(), "direction");
    glUniform2fv(loc, n, vals);

    for (u32 i=0; i<n; i++)
        vals[i] = waves[i].length;
    loc = glGetUniformLocation(shader.getProgram(), "wavelength");
    glUniform1fv(loc, n, vals);

    for (u32 i=0; i<n; i++)
        vals[i] = waves[i].speed;
    loc = glGetUniformLocation(shader.getProgram(), "speed");
    glUniform1fv(loc, n, vals);
}

void WaterSurface::set_waves(std::vector<Wave> waves) {
    assert(waves.size() <= MAX_WAVE_CNT);
    for (auto& wave : waves)
        wave.direction = glm::normalize(wave.direction);
    this->waves = std::move(waves);
    is_wave_change = true;
}

void WaterSurface::add_wave(Wave wave) {
    assert(waves.size()+1 <= MAX_WAVE_CNT);
    wave.direction = glm::normalize(wave.direction);
    waves.push_back(wave);
    is_wave_change = true;
}

std::pair<std::vector<vec2>, std::vector<u32>> get_surface(std::pair<f32, f32> x, std::pair<f32, f32> y, f32 step) {
    u32 cnt_x = (x.second - x.first) / step;
    u32 cnt_y = (y.second - y.first) / step;
    std::vector<vec2> vx(cnt_x*cnt_y); 
    std::vector<u32> idxs; idxs.reserve((cnt_x-1)*(cnt_y-1)*6);
    
    for (u32 i=0; i<cnt_x; i++)
        vx[i*cnt_y] = vec2(x.first, y.first+i*step);
    for (u32 i=0; i<cnt_y; i++)
        vx[i] = vec2(x.first + i*step, y.first);
    
    for (u32 i=1; i<cnt_x; i++) {
        f32 _x = x.first + i*step;
        for (u32 j=1; j<cnt_y; j++) {
            f32 _y = y.first + j*step;
            vx[i*cnt_y+j] = vec2(_x, _y);

            u32 t0 = (i-1) * cnt_y + j-1;
            u32 t1 = t0 + 1;
            u32 t2 = t0 + cnt_y;
            u32 t3 = t2 + 1;
            // adding 2 traingles
            idxs.push_back(t0);
            idxs.push_back(t1);
            idxs.push_back(t2);

            idxs.push_back(t1);
            idxs.push_back(t3);
            idxs.push_back(t2);
        }
    }
    
    return {std::move(vx), std::move(idxs)};
}