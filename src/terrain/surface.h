#pragma once
#include <random>
#include "mesh/renderable.h"
#include "objects/object.h"
#include "shader.h"
#include "terrain.h"
#include "particles/particle_system.h"
#include <memory>
#include <vector>

class MushTree;

class Surface : public Object {
public:
    static Surface create(Object* parent);
    void render(const ppgso::Shader&, ToRender&) override;
private:
    static const std::vector<vec2> MUSHROOM_FOREST_POLYGON;
    static const std::vector<vec2> PLANTS_POLYGON;
    bool is_first_render = true;
    std::mt19937 rng;
    HeightMap hm;
    Surface(Object* parent) : Object(parent), rng(10) {}
    std::vector<std::unique_ptr<Object>> generate_trees(const std::vector<glm::vec2>& poly, u32 count);
    std::vector<std::unique_ptr<Object>> generate_plants(const std::vector<vec2>& poly, u32 count);
};
