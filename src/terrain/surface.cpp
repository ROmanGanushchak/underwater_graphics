#include <memory>
#include "surface.h"
#include "objects/mobject.h"
#include "objects/object.h"

const std::vector<vec2> Surface::MUSHROOM_FOREST_POLYGON = {{50, 50}, {180, 10}, {180, 180}, {10, 180}};
const std::vector<vec2> Surface::PLANTS_POLYGON = {
    {-90, 80},
    {-80, 140},
    {-40, 160},
    {0, 120},
    {-20, 60},
    {-40, 80},
};
// const std::vector<vec2> Surface::PLANTS_POLYGON = {
//     {-200, 0}, {-200, -200}, {0, -200}, {100, -100}, {0, 0}, {-100, 100}
// };

bool is_point_in_polygon(const vec2& point, const std::vector<vec2>& polygon);
bool has_collision(const vec2& pos, const std::vector<vec2>& placed, f32 min_dist);

Surface Surface::create(Object* parent) {
    Surface s(parent);
    auto [terrain, height_map] = Terrain::create(1, -240, 240, 5, 5, &s);
    s.add_child(std::make_unique<Terrain>(std::move(terrain)));
    s.hm = std::move(height_map);

    std::vector<std::unique_ptr<Object>> trees = 
        s.generate_trees(MUSHROOM_FOREST_POLYGON, 40);
    for (auto& t : trees) {
        s.add_child(std::move(t));
    }

    std::vector<std::unique_ptr<Object>> plants = s.generate_plants(PLANTS_POLYGON, 5000); 
    for (auto& p : plants) {
        s.add_child(std::move(p));
    }

    auto geyser = std::make_unique<MObject>("geyser/scene.gltf", &s);
    vec3 geyset_pos(10, 0, 10);
    geyset_pos.y = s.hm.get_height(geyset_pos.x, geyset_pos.z);
    printf("Geyser loc position: %f %f %f\n", geyset_pos.x, geyset_pos.y, geyset_pos.z);
    geyser->position = geyset_pos;
    geyser->scale = vec3(0.2, 0.2, 0.2);
    geyser->update(0);
    s.add_child(std::move(geyser));

    return s;
}

void Surface::render(const ppgso::Shader& shader, ToRender& rs) {
    if (is_first_render) {
        is_first_render = false;
        for (auto& c : this->childs) {
            c->render(shader, rs);
        }
    }
}

std::vector<std::unique_ptr<Object>> Surface::generate_trees(const std::vector<vec2>& poly, u32 count) {
    f32 pos_x1=1e6, pos_x2=-1e6, pos_y1=1e6, pos_y2=-1e6;
    for (auto& p : poly) {
        pos_x1 = glm::min(pos_x1, p.x);
        pos_x2 = glm::max(pos_x2, p.x);
        pos_y1 = glm::min(pos_y1, p.y);
        pos_y2 = glm::max(pos_y2, p.y);
    }

    std::uniform_real_distribution<f32> scale_rng(0.05, 0.1);
    std::uniform_real_distribution<f32> rotation_rng(0, 360);
    std::uniform_real_distribution<f32> x_rng(pos_x1, pos_x2);
    std::uniform_real_distribution<f32> y_rng(pos_y1, pos_y2);

    std::vector<vec2> placed; placed.reserve(count);
    std::vector<std::unique_ptr<Object>> res; res.reserve(count);
    for (u32 i=0; i<count; i++) {
        f32 rotation = rotation_rng(rng);
        f32 scale = scale_rng(rng);
        for (u32 a=0; a<20; a++) {
            f32 x = x_rng(rng), z=y_rng(rng);
            vec2 pos(x, z);
            if (has_collision(pos, placed, 12) 
                || !is_point_in_polygon(pos, MUSHROOM_FOREST_POLYGON))
                continue;
            placed.push_back(pos);

            auto tree = std::make_unique<MObject>("bigmushroom_tree/scene.gltf", this);
            f32 y = hm.get_height(x, z) - 4;
            tree->position = vec3(x, y, z);
            vec3 rot = tree->rotation;
            tree->rotation = vec3(rot.x, rotation, rot.z);
            tree->scale = vec3(scale, scale, scale);
            tree->update(0);
            res.emplace_back(std::move(tree));
            break;
        }
    }

    return std::move(res);
}

std::vector<std::unique_ptr<Object>> Surface::generate_plants(const std::vector<vec2>& poly, u32 count) {
    f32 pos_x1=1e6, pos_x2=-1e6, pos_y1=1e6, pos_y2=-1e6;
    for (auto& p : poly) {
        pos_x1 = glm::min(pos_x1, p.x);
        pos_x2 = glm::max(pos_x2, p.x);
        pos_y1 = glm::min(pos_y1, p.y);
        pos_y2 = glm::max(pos_y2, p.y);
    }
    std::uniform_real_distribution<f32> scale_rng(0.05, 0.15);
    std::uniform_real_distribution<f32> rotation_rng(0, 360);
    std::uniform_real_distribution<f32> x_rng(pos_x1, pos_x2);
    std::uniform_real_distribution<f32> y_rng(pos_y1, pos_y2);

    std::vector<vec2> placed; placed.reserve(count);
    std::vector<std::unique_ptr<Object>> res; res.reserve(count);
    for (u32 i=0; i<count; i++) {
        f32 rotation = rotation_rng(rng);
        f32 scale = scale_rng(rng);
        for (u32 a=0; a<20; a++) {
            f32 x = x_rng(rng), z=y_rng(rng);
            vec2 pos(x, z);
            if (has_collision(pos, placed, 0.2)
                || !is_point_in_polygon(pos, PLANTS_POLYGON))
                continue;
            placed.push_back(pos);

            auto p = std::make_unique<MObject>("marine_plant/scene.gltf", this);
            f32 y = hm.get_height(x, z);
            p->position = vec3(x, y, z);
            vec3 rot = p->rotation;
            p->rotation = vec3(rot.x, rotation, rot.z);
            p->scale = vec3(scale, scale, scale);
            p->update(0);
            res.emplace_back(std::move(p));
            break;
        }
    }
    return std::move(res);
}

bool is_point_in_polygon(const vec2& point, const std::vector<vec2>& polygon) {
    u32 n = polygon.size();
    u32 count = 0;

    for (int i = 0; i < n; i++) {
        vec2 p1 = polygon[i];
        vec2 p2 = polygon[(i + 1) % n];

        if ((point.y > std::min(p1.y, p2.y))
            && (point.y <= std::max(p1.y, p2.y))
            && (point.x <= std::max(p1.x, p2.x))) {
            f64 xIntersect = (point.y - p1.y)
                                    * (p2.x - p1.x)
                                    / (p2.y - p1.y)
                                + p1.x;
            count += p1.x == p2.x || point.x <= xIntersect;
        }
    }
    return count & 1;
}

bool has_collision(const vec2& pos,
                  const std::vector<vec2>& placed,
                  f32 min_dist)
{
    for (auto& t : placed) {
        if (glm::distance(t, pos) < min_dist)
            return true;
    }
    return false;
}