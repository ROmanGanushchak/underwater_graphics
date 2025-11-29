#include "scene.h"
#include "lights/spot_light.h"
#include "mesh/renderable.h"
#include "objects/mushtree.h"
#include "mesh/mesh.h"

Scene::Scene()
    : skybox({"skybox/nx.png", "skybox/px.png", "skybox/py.png", "skybox/ny.png", "skybox/nz.png", "skybox/pz.png"})
{
    // light_system.add_light(new LightSource{{0.0f, 0.0f, -1.5f}, {1.0f, 0.0f, 0.0f}, 1.0f, 5.0f});
    // light_system.add_light(new LightSource{{0.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, 1.0f, 5.0f});
    light_system.add_light(new DirectionalLight{vec3{0.0f,15.0f,0.0f},vec3{1.0f}, {-0.5f, -1.0f, -0.5f}, 1.0f, 250.0f});
    cam_light_index = light_system.add_light(new SpotLight{{0.0f, 0.0f, 3.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, -1.0f}, 1.0f, 10.0f, 30.0f});

    cyclops.emplace_back();
    cyclops.back().position = vec3(10, 0, 10);
    cyclops.back().update(0);
    cyclops.back().render(batch_shader, rs);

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
    bump_test.has_bump = true;
}

void Scene::update(Camera& camera, f32 dt) {
    
}

void Scene::render(const Camera& camera) {
    if (light_system.light_map.find(cam_light_index) != light_system.light_map.end()){
        light_system.light_map.at(cam_light_index)->position = camera.position;
        light_system.light_map.at(cam_light_index)->set_direction(glm::normalize(camera.get_front()));
    }

    glClearColor(.1f,.1f,.1f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDisable(GL_CULL_FACE);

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
}