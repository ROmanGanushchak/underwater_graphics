#pragma once
#include <string>
#include "shader.h"
#include "types.h"

class SkyBox {
public:
    // order right, left, top, bottom, front, back
    SkyBox(const std::vector<std::string>& faces);
    void render(mat4 view, mat4 projection);
    u32 get_texture() const;
private:
    ppgso::Shader shader;
    u32 vao, vbo;
    u32 texture_id;
};
