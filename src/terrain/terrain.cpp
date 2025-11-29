#include <cassert>
#include <vector>
#define STB_PERLIN_IMPLEMENTATION
#include "stb_perlin.h"
#include "mesh/mesh.h"
#include "terrain.h"
#include "types.h"

f32 get_height(f32 x, f32 y, f32 max_height, f32 seed) {
    f32 region = stb_perlin_noise3(x * 0.01f, y * 0.01f, seed+1, 0, 0, 0);  // big zones
    f32 detail = stb_perlin_noise3(x * 0.2f,  y * 0.2f,  seed-1, 0, 0, 0);  // fast changes
    region = pow(region, 2);
    detail = detail;
    // sudden slopes
    // f32 slope = stb_perlin_noise3(x * 0.1f, y * 0.1f, seed-10, 0, 0, 0);
    // slope = (slope + 1.0f) * 0.5f;
    // slope = pow(slope, 12.0f) * 40;

    f32 n = region * 50 + detail/3; // + slope
    return n;
}

void generate(
    std::vector<Vertex>& tx,
    std::vector<u32>& idxs,
    f32 freq, 
    f32 min, 
    f32 max, 
    f32 max_height,
    f32 step
) {
    f32 texture_size = 7;
    u32 cnt = (u32) ((f64)(max - min) / step);
    tx.clear(); 
    idxs.clear();
    u32 rows=cnt, cols=cnt;
    std::vector<std::vector<f32>> heights(rows, std::vector<f32>(cols));
    f32 max_gen_height = 0;
    for (u32 i=0; i < rows; i++) {
        f32 x = min+i*step;
        for (u32 j=0; j<cols; j++) {
            f32 y = min+j*step;
            heights[i][j] = get_height(x, y, max_height, 10);
            max_gen_height = glm::max(max_gen_height, heights[i][j]);
        }
    }

    for (u32 i=0; i<rows; i++) {
        f32 x = min+i*step;
        for (u32 j=0; j<cols; j++) {
            heights[i][j] -= max_gen_height; // add something to determine it
            f32 h = heights[i][j];
            f32 y = min+j*step;
            tx.push_back(Vertex(
                vec3(x, h, y), 
                vec3(0, 1, 0), 
                vec2(x/texture_size, y/texture_size)
            ));
            if (i < 1 || j < 1) continue;
            u32 t0 = (i-1) * cols + j-1;
            u32 t1 = t0 + 1;
            u32 t2 = t0 + cols;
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

    std::vector<vec3> acc(tx.size(), vec3(0));
    for (u32 i=0; i<idxs.size(); i+=3) {
        u32 i0 = idxs[i], i1 = idxs[i+1], i2 = idxs[i+2];
        vec3 n = glm::normalize(glm::cross(
            tx[i1].pos - tx[i0].pos,
            tx[i2].pos - tx[i0].pos
        ));
        acc[i0] += n;
        acc[i1] += n;
        acc[i2] += n;
    }

    for (u32 i=0; i<acc.size(); i++) {
        tx[i].norm = glm::normalize(acc[i]);
        // f32 slope = glm::dot(n, vec3(0,1,0));
        // tx[i].slope = slope;
    }
}