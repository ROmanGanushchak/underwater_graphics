#include "scene.h"
#include "lights/spot_light.h"
#include "mesh/renderable.h"
#include "objects/mushtree.h"
#include "mesh/mesh.h"
#include "water/surface.h"


extern const std::vector<Wave> waves;

Scene::Scene()
    : skybox({"skybox/nx.png", "skybox/px.png", "skybox/py.png", "skybox/ny.png", "skybox/nz.png", "skybox/pz.png"})
    , wsurface({-120.0, 120.0}, {-120.0, 120.0}, 0.5)
    , terrain(1, -120, 120)
{
    // light_system.add_light(new SpotLight{{-3.110998f, 5.482985f, 3.004086f}, {1.0f, 0.0f, 0.0f}, {-0.474693f, 0.751840f, 0.457605f,}, 1.0f, 45.0f, 30.0f});
    // light_system.add_light(new LightSource{{1.698452f, 9.264010f, -34.224136f}, {1.0f, 0.0f, 0.0f}, 1.0f, 45.0f});
    light_system.add_light(new DirectionalLight{vec3{0.0f},vec3{1.0f}, {0.0f, -1.0f, -0.5f}, 1.0f, 250.0f});
    // cam_light_index = light_system.add_light(new SpotLight{{0.0f, 0.0f, 3.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, -1.0f}, 1.0f, 10.0f, 30.0f});

    cyclops.emplace_back();
    cyclops.back().position = vec3(10, 0, 10);
    cyclops.back().update(0);
    cyclops.back().render(batch_shader, rs);


    // cyclops.emplace_back();
    // cyclops.back().position = vec3(20, 0, 10);
    // cyclops.back().update(0);
    // cyclops.back().render(batch_shader, rs);

    vec3 norm(0, 1, 0);
    std::vector<Vertex> verts = {
        Vertex({-1.0f, 0.0f, 1.0f}, norm, {0,1}),
        Vertex({ -1.0f, 0.0f, -1.0f}, norm, {0,0}),
        Vertex({ 1.0f, 0.0f,  -1.0f}, norm, {1,0}),
        Vertex({1.0f, 0.0f,  1.0f}, norm, {1,1}),
    };

    std::vector<u32> indices = {
        0, 1, 2,
        0, 2, 3
    };
    for (u32 i=0; i<verts.size(); i++) {
        verts[i].tan = vec3(1, 0, 0);
        verts[i].bitan = vec3(0, 0, 1);
    }

    Texture *diffuse = Texture::mapper.get("concrete/Concrete012_1K-JPG_Color.jpg");
    diffuse->type = TextureType::DIFFUSE;
    Texture *normal = Texture::mapper.get("concrete/Concrete012_1K-JPG_NormalGL.jpg");
    normal->type = TextureType::NORMAL;
    bump_test = Mesh(
        verts,
        indices,
        {diffuse, normal}
    );
    std::vector<Vertex> verts1 = {
        Vertex({-1.0f, 1.0f, 1.0f}, norm, {0,1}),
        Vertex({ -1.0f, 1.0f, -1.0f}, norm, {0,0}),
        Vertex({ 1.0f, 1.0f,  -1.0f}, norm, {1,0}),
        Vertex({1.0f, 1.0f,  1.0f}, norm, {1,1}),
    };
    bump_test1 = Mesh(
        verts1,
        indices,
        {diffuse, normal}
    );
    std::vector<Vertex> verts2 = {
        Vertex({-1.0f, 2.0f, 1.0f}, norm, {0,1}),
        Vertex({ -1.0f, 2.0f, -1.0f}, norm, {0,0}),
        Vertex({ 1.0f, 2.0f,  -1.0f}, norm, {1,0}),
        Vertex({1.0f, 2.0f,  1.0f}, norm, {1,1}),
    };
    bump_test2 = Mesh(
        verts2,
        indices,
        {diffuse, normal}
    );
    bump_test.has_bump = true;
    
    wsurface.set_waves(waves);
}

void Scene::update(Camera& camera, f32 dt) {
    f64 time = glfwGetTime();
    wsurface.update(time);

    particle_test.update(dt);
}

void Scene::render(const Camera& camera) {
    if (light_system.light_map.find(cam_light_index) != light_system.light_map.end()){
        light_system.light_map.at(cam_light_index)->position = camera.position;
        light_system.light_map.at(cam_light_index)->set_direction(-glm::normalize(camera.get_front()));
        // auto pos = camera.position;
        // auto dir = glm::normalize(camera.get_front());
        // printf("Pos: %ff, %ff, %ff\nDir: %ff, %ff, %ff\n", pos.x, pos.y, pos.z, dir.x, dir.y, dir.z);
    }
    
    s_current_scene = this;
    light_system.render_shadow_maps(&Scene::static_render_depth_callback);
    s_current_scene = nullptr;
    
    glBindFramebuffer(GL_FRAMEBUFFER, camera.post_fbo);
    glViewport(0, 0, 912, 628);
    glClearColor(.1f, .1f, .1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glViewport(0, 0, 912, 628);
    
    glClearColor(.1f,.1f,.1f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDisable(GL_CULL_FACE);

    wsurface.render(camera.projectionMatrix, camera.viewMatrix, camera.position, skybox.get_texture());

    axis_shader.use();
    axis_shader.setUniform("ViewMatrix", camera.viewMatrix);
    axis_shader.setUniform("ProjectionMatrix", camera.projectionMatrix);
    axis_shader.setUniform("ModelMatrix", mat4(1));
    axis.render();

    backpack_shader.use();
    backpack_shader.setUniform("view", camera.viewMatrix);
    backpack_shader.setUniform("projection", camera.projectionMatrix);
    backpack_shader.setUniform("useTexture", true);
    backpack_shader.setUniform("materialColor", mat4(1));
    backpack_shader.setUniform("model", mat4(1));
    
    light_system.apply(backpack_shader);
    terrain.render(backpack_shader);

    batch_shader.use();
    batch_shader.setUniform("view", camera.viewMatrix);
    batch_shader.setUniform("projection", camera.projectionMatrix);

    auto q = Renderable(&bump_test, &batch_shader, 1);
    q.render_single(light_system, mat4(1));

    q = Renderable(&bump_test1, &batch_shader, 1);
    q.render_single(light_system, mat4(1));

    q = Renderable(&bump_test2, &batch_shader, 1);
    q.render_single(light_system, mat4(1));

    std::vector<Renderable*> transparents;
    for (auto& r : rs) {
        if (r.second.has_transparent)
            transparents.push_back(&r.second);
        else 
            r.second.render(light_system);
    }

    // all non-transparent object rendered
    skybox.render(camera.viewMatrix, camera.projectionMatrix);
    
    // transparent render
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    struct TransparentItem {
        mat4 model;
        Renderable* renderable;
        f32 dist;
        TransparentItem(const mat4& model, Renderable* r, f32 dist)
            : model(model), renderable(r), dist(dist) {}
    };

    std::vector<TransparentItem> transparent_sorted;
    for (u32 i=0; i<transparents.size(); i++) {
        for (const mat4& m : transparents[i]->models) {
            f32 d = glm::distance(camera.position, vec3(m[3]));
            transparent_sorted.push_back(TransparentItem(m, transparents[i], d));
        }
    }
    std::sort(transparent_sorted.begin(), transparent_sorted.end(),
        [](auto& a, auto& b){ return a.dist > b.dist; });
    for (auto r : transparent_sorted) {
        r.renderable->render_single(light_system, r.model);
    }

	glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);


    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glClear(GL_COLOR_BUFFER_BIT);

    post_shader.setUniform("is_underwater", camera.position.y <= camera.water_level);
    
    f32 blur_str = 2.25f;

    f32 offsetX = blur_str / 912;
    f32 offsetY = blur_str / 628;
    
    post_shader.setUniform("offset_x", offsetX);
    post_shader.setUniform("offset_y", offsetY);

    

    post_shader.use();
    glBindVertexArray(camera.quad_vao);
    glDisable(GL_DEPTH_TEST);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, camera.post_tex);

    glDrawArrays(GL_TRIANGLES, 0, 6);

}

Scene* Scene::s_current_scene = nullptr;
void Scene::render_depth_pass(const mat4& lightSpaceMatrix) {
    depth_shader.use();
    depth_shader.setUniform("lightSpaceMatrix", lightSpaceMatrix);
    
    depth_shader.setUniform("model", mat4(1));
    terrain.render_depth_only(depth_shader);
    
    depth_shader.setUniform("model", mat4(1));
    bump_test.render_depth_only(depth_shader);
    
    for (auto& r : rs) {
        for (const mat4& model : r.second.models) {
            depth_shader.setUniform("model", model);
            r.second.mesh->render_depth_only(depth_shader);
        }
    }
}

const std::vector<Wave> waves = {
    Wave(0.22f,  25.0f, 1.0f, glm::normalize(vec2( 1.0f, 0.0f))),
    Wave(0.19f,  16.0f, 1.5f, glm::normalize(vec2(-0.5f, 0.8f))),
    Wave(0.16f,  12.0f, 1.8f, glm::normalize(vec2(0.3f, -1.0f))),
    Wave(0.14f,  35.0f, 0.5f, glm::normalize(vec2(-1.0f, -0.2f))),
    Wave(0.12f,   8.0f, 2.3f, glm::normalize(vec2(0.9f, 0.4f))),
    Wave(0.10f,  28.0f, 1.0f, glm::normalize(vec2(-0.3f, -1.0f))),
    Wave(0.09f,  20.0f, 1.3f, glm::normalize(vec2(0.1f, 1.0f))),
    Wave(0.08f,   6.0f, 2.8f, glm::normalize(vec2(-0.7f, 0.7f))),
    Wave(0.07f,  14.0f, 1.9f, glm::normalize(vec2(0.5f, -0.9f))),
    Wave(0.05f,  40.0f, 0.7f, glm::normalize(vec2(-0.9f, 0.0f))),
    Wave(0.04f,  10.0f, 2.4f, glm::normalize(vec2(0.8f, 0.2f))),
    Wave(0.035f,  5.5f, 3.2f, glm::normalize(vec2(-0.4f, -1.0f))),
    Wave(0.03f,  18.0f, 1.5f, glm::normalize(vec2( 0.2f,  1.0f))),
    Wave(0.025f,  9.0f, 2.6f, glm::normalize(vec2(-0.6f,  0.8f))),
    Wave(0.02f,   4.0f, 3.5f, glm::normalize(vec2( 0.7f, -0.4f))),
    Wave(0.018f,  3.2f, 3.8f, glm::normalize(vec2(-0.3f,  0.9f)))
};