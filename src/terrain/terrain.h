#pragma once
#include "../types.h"
#include "../mesh.h"

struct TerrainVertex {
    vec3 pos;
    vec3 norm;
    TerrainVertex(vec3 pos) : pos(pos), norm(0, 1, 0) {}
};
const std::vector<AttribLayout> terrain_vertex_layout = {
    {0, 3, GL_FLOAT, GL_FALSE, sizeof(TerrainVertex), offsetof(TerrainVertex, pos)},
    {1, 3, GL_FLOAT, GL_FALSE, sizeof(TerrainVertex), offsetof(TerrainVertex, norm)},
};

void generate(std::vector<TerrainVertex>& tx, std::vector<u32>& idxs, f32 freq = 0.002, f32 min=-1000, f32 max=1000, f32 max_height = 20, f32 step=0.5);

class TerrainMesh {
private:
    MeshBuffers mb;
    std::vector<TerrainVertex> tx;
    std::vector<u32> idxs;
public:
    TerrainMesh(
        f32 freq = 1,
        f32 min=-1, 
        f32 max=1, 
        f32 max_height = 3,
        f32 step=0.1
    ) : mb(0,0,0) {
        generate(tx, idxs, freq, min, max, max_height, step);
        printf("Number of terrain vertexes: %d, triangles: %d\n", tx.size(), idxs.size()/3);
        mb = MeshBuffers::create(
            tx.data(), 
            tx.size()*sizeof(tx[0]), 
            idxs.data(), 
            idxs.size()*sizeof(idxs[0]), 
            terrain_vertex_layout);
    }

    ~TerrainMesh() {
        printf("destry called\n");
        mb.destroy();
    }

    void render() {
        mb.bind();
        glDrawElements(GL_TRIANGLES, idxs.size(), GL_UNSIGNED_INT, 0);
    }
};

