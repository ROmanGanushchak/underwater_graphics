#pragma once
#include "mesh/renderable.h"
#include "objects/object.h"
#include "mesh/mesh.h"
#include "mesh/texture.h"
#include "shader.h"
#include "types.h"
#include <cstddef>
#include <utility>

struct HeightMap {
    std::vector<std::vector<f32>> heights;
    std::vector<std::vector<vec3>> normals;
    f32 min, max, step;
    HeightMap() {}
    HeightMap(std::vector<std::vector<f32>> hs, std::vector<std::vector<vec3>> norms, f32 min, f32 max, f32 step);
    f32 get_height(f32 x, f32 y) const;
    vec3 get_normal(f32 x, f32 y) const;
};

HeightMap generate(std::vector<Vertex>& tx, std::vector<u32>& idxs, f32 freq = 0.002, f32 min=-1000, f32 max=1000, f32 max_height = 20, f32 step=0.5);

class Terrain : public Object {
private:
    Mesh mesh;
    Terrain(Object* parent) : Object(parent) {}
public:
    static std::pair<Terrain, HeightMap> create(
        f32 freq = 1,
        f32 min = -120,
        f32 max = 120,
        f32 max_height = 5,
        f32 step = 0.2,
        Object* parent = nullptr
    ) {
        Terrain t(parent);

        std::vector<Vertex> tx;
        std::vector<u32> idxs;

        HeightMap height_map = generate(tx, idxs, freq, min, max, max_height, step);

        printf("Number of terrain vertexes: %lld, triangles: %lld\n",
               tx.size(), idxs.size() / 3);

        std::vector<Texture*> textures;
        Texture* t1 = Texture::mapper.get("concrete/Concrete012_1K-JPG_Color.jpg");
        t1->type = TextureType::DIFFUSE;
        // Texture* t2 = Texture::mapper.get("concrete/Concrete012_1K-JPG_NormalGL.jpg");
        // t1->type = TextureType::NORMAL;
        textures.emplace_back(t1);
        // textures.emplace_back(t2);

        t.mesh = Mesh(std::move(tx), std::move(idxs), std::move(textures));
        return {std::move(t), std::move(height_map)};
    }

    void render(const ppgso::Shader &shader, ToRender& rs) {
        auto it = rs.find({&mesh, &shader});
        if (it != rs.end()) {
            it->second.add_model(model_matrix);
        } else {
            auto r = Renderable(&mesh, &shader, 1);
            r.add_model(model_matrix);
            rs[{&mesh, &shader}] = std::move(r);
        }
    }

    // ToDo! consider removing it after the object inheretence change
    void render_depth_only(const ppgso::Shader& shader) {
        mesh.render_depth_only(shader);
    }
};
