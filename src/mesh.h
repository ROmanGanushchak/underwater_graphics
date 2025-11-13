#pragma once
#include "types.h"
#include <ppgso/ppgso.h>

struct MeshBuffers {
    u32 vao, vbo, ebo;
    MeshBuffers(u32 vao, u32 vbo, u32 ebo) : 
        vao(vao), vbo(vbo), ebo(ebo) {}
    void destroy() {
        // printf("mb deconstroct\n");
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
        glDeleteBuffers(1, &ebo);
        vao = 0; vbo = 0; ebo = 0;
    }
    static MeshBuffers create(const void* vertices, u32 vertices_size, const u32* indeces, u32 indeces_size) {
        u32 vao, vbo, ebo;
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glGenBuffers(1, &ebo);
        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices_size, vertices, GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indeces_size, indeces, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        // unbind
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        return MeshBuffers(vao, vbo, ebo);
    }
};