#pragma once
#include <vector>
#include "../mesh/mesh_buffers.h"
#include "types.h"

namespace {
struct V { vec3 pos; vec3 color; };
std::vector<V> verts = {
    // X axis (red)
    {{-1, 0, 0}, {1, 0, 0}},
    {{ 1, 0, 0}, {1, 0, 0}},

    // Y axis (green)
    {{0, -1, 0}, {0, 1, 0}},
    {{0,  1, 0}, {0, 1, 0}},

    // Z axis (blue)
    {{0, 0,-1}, {0, 0, 1}},
    {{0, 0, 1}, {0, 0, 1}},
};
const std::vector<u32> idxs = {
    0,1,
    2,3,
    4,5
};
const std::vector<AttribLayout> layout = {
    {0, 3, GL_FLOAT, GL_FALSE, sizeof(V), offsetof(V,pos)},
    {1, 3, GL_FLOAT, GL_FALSE, sizeof(V), offsetof(V,color)}
};
}

class Axis {
private:
    MeshBuffers mb;
public:
    Axis() : mb(0,0,0) {
        mb = MeshBuffers::create(
            verts.data(), verts.size() * sizeof(V),
            idxs.data(), idxs.size() * sizeof(u32),
            layout
        );
    }

    ~Axis() {
        mb.destroy();
    }

    void render() {
        mb.bind();
        glDrawElements(GL_LINES, 6, GL_UNSIGNED_INT, 0);
        mb.unbind();
    }
};
