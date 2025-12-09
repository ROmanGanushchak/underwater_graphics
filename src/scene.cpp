#include "scene.h"
#include "lights/spot_light.h"
#include "mesh/renderable.h"
#include "mesh/mesh.h"
#include "objects/fish_group.h"
#include "water/surface.h"


extern const std::vector<Wave> waves;

Scene::Scene()
    : skybox({"skybox/nx.png", "skybox/px.png", "skybox/py.png", "skybox/ny.png", "skybox/nz.png", "skybox/pz.png"})
    , wsurface({-120.0, 120.0}, {-120.0, 120.0}, 0.5)
    , terrain(1, -120, 120)
    , fish_group(10, vec3(4, 4, 4))
{
    light_system.add_light(new SpotLight{{2.593609f, -15.226972f, -16.461208f}, {1.0f, 0.0f, 0.0f}, {-0.684982f, 0.504527f, 0.525597f}, 1.0f, 45.0f, 30.0f});
    // light_system.add_light(new LightSource{{1.698452f, 9.264010f, -34.224136f}, {1.0f, 0.0f, 0.0f}, 1.0f, 45.0f});
    light_system.add_light(new DirectionalLight{vec3{0.0f},vec3{1.0f}, {0.0f, -1.0f, -0.5f}, 1.0f, 250.0f});
    cam_light_index = light_system.add_light(new SpotLight{{0.0f, 0.0f, 3.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, 1.0f, 10.0f, 30.0f});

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

    vec3 tilted_norm = glm::normalize(vec3{1.0f, 1.0f, 0.0f});
    std::vector<Vertex> verts2 = {
        Vertex({0.0f, -5.0f, 1.0f}, tilted_norm, {0,1}),
        Vertex({0.0f, -5.0f, -1.0f}, tilted_norm, {0,0}),
        Vertex({2.0f, -7.0f, -1.0f}, tilted_norm, {1,0}),
        Vertex({2.0f, -7.0f, 1.0f}, tilted_norm, {1,1}),
    };

    Vertex v2[4] = {verts2[0],verts2[1],verts2[2],verts2[3]};
    particle_test.add_collision_plane(CollisionPlane{v2, 0.5f});

    bump_test2 = Mesh(
        verts2,
        indices,
        {diffuse, normal}
    );
    bump_test.has_bump = true;
    
    wsurface.set_waves(waves);

    // tree.render(batch_shader, rs);
    fish.render(batch_shader, rs);

    fish_group.position = vec3(-10, 3, -10);
    fish_group.update(0);
}

void Scene::update(Camera& camera, f32 dt) {
    f64 time = glfwGetTime();
    wsurface.update(time);
    
    fish_group.update(dt);

    particle_test.update(dt);
}

void Scene::render(const Camera& camera) {
    f64 time = glfwGetTime();
    if (light_system.light_map.find(cam_light_index) != light_system.light_map.end()){
        vec3 right_offset = glm::normalize(glm::cross(camera.get_front(), camera.get_up())) * 0.5f;
        vec3 forward_offset = camera.get_front() * 0.3f;
        light_system.light_map.at(cam_light_index)->position = camera.position + right_offset + forward_offset;
        light_system.light_map.at(cam_light_index)->set_direction(-glm::normalize(camera.get_front()));
        // auto pos = camera.position;
        // auto dir = glm::normalize(camera.get_front());
        // printf("Pos: %ff, %ff, %ff\nDir: %ff, %ff, %ff\n", pos.x, pos.y, pos.z, dir.x, dir.y, dir.z);
    }

    for (auto& r : rs) {
        r.second->clean_one_frame_models();
    }
    // one-time renders have to go after clean
    
    s_current_scene = this;
    light_system.render_shadow_maps(&Scene::static_render_depth_callback);
    s_current_scene = nullptr;
    
    glBindFramebuffer(GL_FRAMEBUFFER, camera.post_fbo);
    glViewport(0, 0, 912, 628);
    glClearColor(.1f, .1f, .1f, 1.0f);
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
    backpack_shader.setUniform("viewPos", camera.position);
    backpack_shader.setUniform("materialShininess", 32.0f);
    backpack_shader.setUniform("materialSpecStr", 0.5f);
        
    
    light_system.apply(backpack_shader);
    terrain.render(backpack_shader);

    batch_shader.use();
    batch_shader.setUniform("view", camera.viewMatrix);
    batch_shader.setUniform("projection", camera.projectionMatrix);
    batch_shader.setUniform("isFishAnimation", false);
    fish_group.render(batch_shader, rs);


    auto q = Renderable(&bump_test, &batch_shader, 1);
    q.render_single(light_system, mat4(1));

    q = Renderable(&bump_test1, &batch_shader, 1);
    q.render_single(light_system, mat4(1));

    q = Renderable(&bump_test2, &batch_shader, 1);
    q.render_single(light_system, mat4(1));


    particle_test.render(batch_shader, rs);


    std::vector<RenderableI*> transparents;
    for (auto& r : rs) {
        if (r.second->has_transparent)
            transparents.push_back(r.second.get());
        else 
            r.second->render(light_system, (f32)time);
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
        RenderableI* renderable;
        f32 dist;
        TransparentItem(const mat4& model, RenderableI* r, f32 dist)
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

    post_shader.use();
    
    post_shader.setUniform("is_underwater", camera.position.y <= camera.water_level);
    
    f32 blur_str = 2.25f;

    f32 offsetX = blur_str / 912;
    f32 offsetY = blur_str / 628;
    
    post_shader.setUniform("offset_x", offsetX);
    post_shader.setUniform("offset_y", offsetY);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, camera.depth_tex);
    post_shader.setUniform("depthTex", 1);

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
        for (const mat4& model : r.second->models) {
            depth_shader.setUniform("model", model);
            r.second->mesh->render_depth_only(depth_shader);
        }
    }
}

const std::vector<Wave> waves = {
    Wave(0.22f,  25.0f, 1.0f, vec2( 1.0f, 0.0f)),
    Wave(0.19f,  16.0f, 1.5f, vec2(-0.5f, 0.8f)),
    Wave(0.16f,  12.0f, 1.8f, vec2(0.3f, -1.0f)),
    Wave(0.14f,  35.0f, 0.5f, vec2(-1.0f, -0.2f)),
    Wave(0.12f,   8.0f, 2.3f, vec2(0.9f, 0.4f)),
    Wave(0.10f,  28.0f, 1.0f, vec2(-0.3f, -1.0f)),
    Wave(0.09f,  20.0f, 1.3f, vec2(0.1f, 1.0f)),
    Wave(0.08f,   6.0f, 2.8f, vec2(-0.7f, 0.7f)),
    Wave(0.07f,  14.0f, 1.9f, vec2(0.5f, -0.9f)),
    Wave(0.05f,  40.0f, 0.7f, vec2(-0.9f, 0.0f)),
    Wave(0.04f,  10.0f, 2.4f, vec2(0.8f, 0.2f)),
    Wave(0.035f,  5.5f, 3.2f, vec2(-0.4f, -1.0f)),
    Wave(0.03f,  18.0f, 1.5f, vec2( 0.2f,  1.0f)),
    Wave(0.025f,  9.0f, 2.6f, vec2(-0.6f,  0.8f)),
    Wave(0.02f,   4.0f, 3.5f, vec2( 0.7f, -0.4f)),
    Wave(0.018f,  3.2f, 3.8f, vec2(-0.3f,  0.9f))
};