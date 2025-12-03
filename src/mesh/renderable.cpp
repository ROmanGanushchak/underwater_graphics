#include "renderable.h"
#include "lights/light_system.h"
#include "mesh/mesh.h"
#include <cassert>

RenderableI::RenderableI(const Mesh* mesh, const ppgso::Shader* shader, bool has_transparent, u32 max_model_cnt)
    : has_transparent(has_transparent)
    , max_model_cnt(max_model_cnt)
    , to_remove_cnt(0)
    , mesh(mesh)
    , shader(shader) {}

void RenderableI::clean_one_frame_models() {
    if (!to_remove_cnt) return;
    u32 org = models.size();
    for (u32 i=0; i<models.size(); ) {
        if (is_infs[i]) {
            i++;
            continue;
        }
        models[i] = models.back();
        models.pop_back();
        is_infs[i] = is_infs.back();
        is_infs.pop_back();
    }
    dassert(to_remove_cnt == org-models.size());
    to_remove_cnt = 0;
}

void RenderableI::add_model(const mat4& model, bool is_inf) {
    assert(models.size() != max_model_cnt);
    models.push_back(model);
    is_infs.push_back(is_inf);
    to_remove_cnt += !is_inf;
}

Renderable::Renderable(const Mesh* mesh, const ppgso::Shader* shader, u32 max_count)
    : RenderableI(mesh, shader, has_transparent, max_count)
{
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, mesh->get_vbo());
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->get_ebo());

    Vertex::setup_vertix_attributes();

    setup_instance_buffer(max_count);
    models.reserve(max_count);
    is_infs.reserve(max_count);
    this->has_transparent = mesh->has_transparent;
}

void Renderable::setup_instance_buffer(u32 max_count) {
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, max_count * sizeof(glm::mat4), nullptr, GL_DYNAMIC_DRAW);
    
    u32 stride = sizeof(glm::mat4);
    for (u32 i = 0; i < 4; i++) {
        u32 idx = VERTEX_ATTRIB_CNT + i;
        glEnableVertexAttribArray(idx);
        glVertexAttribPointer(idx, 4, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(glm::vec4) * i));
        glVertexAttribDivisor(idx, 1);
    }

    glBindVertexArray(0);
}

void Renderable::set_up_uniform() const {
    shader->setUniform("useTexture", mesh->is_tex);
    shader->setUniform("materialColor", mesh->color);
    shader->setUniform("isBumpMap", mesh->has_bump);
}

void Renderable::render_single(LightSystem& light, mat4 model) {
    shader->use();
    set_up_uniform();
    light.apply(*shader);
    
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferSubData(
        GL_ARRAY_BUFFER,
        0,
        1 * sizeof(glm::mat4),
        &model
    );

    mesh->bind_textures(*shader);

    glBindVertexArray(vao);
    glDrawElements(
        GL_TRIANGLES,
        mesh->indices.size(),
        GL_UNSIGNED_INT,
        nullptr
    );

    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
}

void Renderable::render(LightSystem& light, f32 t) const {
    if (models.empty()) return;
    shader->use();
    set_up_uniform();
    shader->setUniform("time", t);
    light.apply(*shader);
    
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferSubData(
        GL_ARRAY_BUFFER,
        0,
        models.size() * sizeof(glm::mat4),
        models.data()
    );

    mesh->bind_textures(*shader);

    glBindVertexArray(vao);
    glDrawElementsInstanced(
        GL_TRIANGLES,
        mesh->indices.size(),
        GL_UNSIGNED_INT,
        nullptr,
        models.size()
    );

    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
}

FishRenderable::FishRenderable(const Mesh* mesh, const ppgso::Shader* shader, u32 max_count)
    : Renderable(mesh, shader, max_count) {}


void FishRenderable::render(LightSystem& light, f32 t) const {
    printf("Fish render called\n");
    shader->use();
    shader->setUniform("isFishAnimation", true);

    Renderable::render(light, t);
    shader->setUniform("isFishAnimation", false);
}
