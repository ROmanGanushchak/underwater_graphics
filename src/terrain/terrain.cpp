#include <vector>
#define STB_PERLIN_IMPLEMENTATION
#include "stb_perlin.h"
#include "../types.h"
#include "terrain.h"

void generate(
    std::vector<TerrainVertex>& tx, 
    std::vector<u32>& idxs,
    f32 freq, 
    f32 min, 
    f32 max, 
    f32 max_height,
    f32 step
) {
    u32 cnt = (u32) ((f64)(max - min) / step);
    tx.clear(); 
    idxs.clear();
    u32 rows=cnt, cols=cnt;
    for (u32 i=0; i < cnt; i++) {
        f32 x = min+i*step;
        for (u32 j=0; j<cnt; j++) {
            f32 y = min+j*step;
            f32 n = stb_perlin_noise3(
                x * freq,
                y * freq,
                0.0f,
                0,0,0
            ); // returns in [-1, 1]
            f32 h = (n + 1) * max_height * 0.5f;
            tx.push_back(TerrainVertex(vec3(x, h, y)));
            printf("%f\n", h);
            if (i < 1 || j < 1) continue;
            u32 t0 = (i-1) * cols + j-1;
            u32 t1 = t0 + 1;
            u32 t2 = t0 + cols;
            u32 t3 = t2 + 1;
            // adding 2 traingles
            idxs.push_back(t0);
            idxs.push_back(t2);
            idxs.push_back(t1);
            idxs.push_back(t1);
            idxs.push_back(t2);
            idxs.push_back(t3);
        }
    }

    std::vector<vec3> acc(tx.size(), vec3(0));
    for (u32 i=0; i<tx.size(); i+=3) {
        u32 i0 = idxs[i], i1 = idxs[i+1], i2 = idxs[i+2];
        vec3 n = glm::normalize(glm::cross(tx[i1].pos - tx[i0].pos, tx[i2].pos - tx[i1].pos));
        acc[i0] += n;
        acc[i1] += n;
        acc[i2] += n;
    }

    for (u32 i=0; i<acc.size(); i++)
        tx[i].norm = glm::normalize(acc[i]);
}