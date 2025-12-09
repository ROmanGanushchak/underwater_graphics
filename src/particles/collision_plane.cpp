#include "collision_plane.h"


bool CollisionPlane::is_colliding(vec3 P) const {

    for (i32 i = 0; i < 4; i++) {
        const vec3& A = plane_vertices[i].pos;
        const vec3& B = plane_vertices[(i+1) % 4].pos;

        vec3 edge = B - A;
        vec3 toPoint = P - A;

        vec3 crossProd = glm::cross(edge, toPoint);

        const vec3 planeNormal = normal;

        if (glm::dot(crossProd, planeNormal) < 0) {
            return false;
        }
    }
    return true;
}


bool aabb_overlap_sphere(const BoundingBoxAABB& box, const vec3& center, f32 r) {
    vec3 closest = glm::clamp(center, box.min, box.max);
    vec3 diff = center - closest;
    return glm::dot(diff, diff) <= r * r;
}


bool sphere_plane_pan_col(const CollisionPlane& pl, const vec3& center, f32 radius, vec3& out_contact_point, vec3& outNormal, f32& out_pen)
{
    f32 dist = glm::dot(pl.normal, center) + pl.d;
    vec3 proj = center - dist * pl.normal;


    vec3 rel = proj - pl.center;
    f32 localX = glm::dot(rel, pl.tangent);
    f32 localY = glm::dot(rel, pl.bitangent);

    if (std::abs(localX) <= pl.half_size.x + 1e-6f && std::abs(localY) <= pl.half_size.y + 1e-6f) {
        f32 absDist = std::abs(dist);
        if (absDist <= radius) {
            out_contact_point = proj;
            outNormal = (dist > 0.0f) ? pl.normal : -pl.normal;
            out_pen = radius - absDist;
            return true;
        }
    }
    return false;
}