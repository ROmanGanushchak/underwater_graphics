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

HeightMap generate(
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
    std::vector<vec3> tan_acc(tx.size(), vec3(0));
    for (u32 i=0; i<idxs.size(); i+=3) {
        u32 i0 = idxs[i], i1 = idxs[i+1], i2 = idxs[i+2];
        vec3 n = glm::normalize(glm::cross(
            tx[i1].pos - tx[i0].pos,
            tx[i2].pos - tx[i0].pos
        ));
        acc[i0] += n;
        acc[i1] += n;
        acc[i2] += n;

        // tangent / bitangent
        const vec3& v0 = tx[i0].pos;
        const vec3& v1 = tx[i1].pos;
        const vec3& v2 = tx[i2].pos;
        const vec2& uv0 = tx[i0].uv;
        const vec2& uv1 = tx[i1].uv;
        const vec2& uv2 = tx[i2].uv;
        vec3 edge1 = v1 - v0;
        vec3 edge2 = v2 - v0;
        vec2 deltaUV1 = uv1 - uv0;
        vec2 deltaUV2 = uv2 - uv0;

        f32 f = 1.0f / (deltaUV1.x * deltaUV2.y - deltaUV2.x * deltaUV1.y);
        vec3 tangent = f * (deltaUV2.y * edge1 - deltaUV1.y * edge2);

        tan_acc[i0] += tangent; tan_acc[i1] += tangent; tan_acc[i2] += tangent;
    }

    bool is_first = true;
    for (u32 i=0; i<acc.size(); i++) {
        tx[i].norm = glm::normalize(acc[i]);
        tx[i].tan = glm::normalize(tan_acc[i]);
        tx[i].bitan = glm::cross(tx[i].norm, tx[i].tan);
        if (is_first) {
            printf("vertex: (%f %f %f), (%f %f %f), (%f %f %f)\n", 
                tx[i].norm.x, tx[i].norm.y, tx[i].norm.z, 
                tx[i].tan.x, tx[i].tan.y, tx[i].tan.z,
                tx[i].bitan.x, tx[i].bitan.y, tx[i].bitan.z
            );
            is_first = false;
        }
    }

    std::vector<std::vector<vec3>> norms(rows, std::vector<vec3>(cols));
    for (u32 i=0; i<rows; i++) {
        for (u32 j=0; j<cols; j++) {
            norms[i][j] = tx[i * cols + j].norm;
        }
    }

    return HeightMap(std::move(heights), std::move(norms), min, max, step);
}

HeightMap::HeightMap(std::vector<std::vector<f32>> hs, std::vector<std::vector<vec3>> norms, f32 min, f32 max, f32 step)
    : heights(std::move(hs)), normals(std::move(norms)), min(min), max(max), step(step) {}

f32 HeightMap::get_height(f32 x, f32 y) const {
    f32 fx = (x - min) / step;
    f32 fy = (y - min) / step;
    u32 ix = glm::clamp((int)fx, 0, (int)heights.size()-2);
    u32 iy = glm::clamp((int)fy, 0, (int)heights[0].size()-2);
    f32 dx = fx - ix;
    f32 dy = fy - iy;

    f32 h00 = heights[ix][iy];
    f32 h10 = heights[ix+1][iy];
    f32 h01 = heights[ix][iy+1];
    f32 h11 = heights[ix+1][iy+1];

    return h00*(1-dx)*(1-dy) + h10*dx*(1-dy) + h01*(1-dx)*dy + h11*dx*dy;
}

vec3 HeightMap::get_normal(f32 x, f32 y) const {
    f32 fx = (x - min) / step;
    f32 fy = (y - min) / step;
    u32 ix = glm::clamp((int)fx, 0, (int)normals.size()-2);
    u32 iy = glm::clamp((int)fy, 0, (int)normals[0].size()-2);
    f32 dx = fx - ix;
    f32 dy = fy - iy;

    const vec3& n00 = normals[ix][iy];
    const vec3& n10 = normals[ix+1][iy];
    const vec3& n01 = normals[ix][iy+1];
    const vec3& n11 = normals[ix+1][iy+1];

    // bilinear interpolation and normalize
    vec3 n = n00*(1-dx)*(1-dy) + n10*dx*(1-dy) + n01*(1-dx)*dy + n11*dx*dy;
    return glm::normalize(n);
}