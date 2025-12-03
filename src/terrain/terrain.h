#pragma once
#include "types.h"
#include "mesh/mesh.h"
#include "mesh/texture.h"

void generate(std::vector<Vertex>& tx, std::vector<u32>& idxs, f32 freq = 0.002, f32 min=-1000, f32 max=1000, f32 max_height = 20, f32 step=0.5);

class TerrainMesh {
private:
    Mesh mesh;
public:
    TerrainMesh(
        f32 freq = 1,
        f32 min=-120,
        f32 max=120,
        f32 max_height = 5,
        f32 step=0.2
    ) {
        std::vector<Vertex> tx;
        std::vector<u32> idxs;
        generate(tx, idxs, freq, min, max, max_height, step);
        printf("Number of terrain vertexes: %lld, triangles: %lld\n", tx.size(), idxs.size()/3);
        std::vector<Texture*> textures;
        Texture* t1 = Texture::mapper.get("underwater_sand.jpg");
        t1->type = TextureType::DIFFUSE;
        textures.emplace_back(t1);
        Texture* t2 = Texture::mapper.get("seaside_rock.jpg");
        t2->type = TextureType::DIFFUSE;
        textures.emplace_back(t2);

        mesh = Mesh(std::move(tx), std::move(idxs), std::move(textures));
    }

    void render(const ppgso::Shader &shader) {
        mesh.render(shader);
    }

    void render_depth_only(const ppgso::Shader& shader) {
        mesh.render_depth_only(shader);
    }
};
