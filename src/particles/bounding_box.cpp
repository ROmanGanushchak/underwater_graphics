#include "bounding_box.h"
#include "types.h"
#include "collision_plane.h"


BoundingBoxAABB build_plane_aabb(const CollisionPlane& pl) {
    vec3 c = pl.center;
    vec3 t = pl.tangent * pl.half_size.x;
    vec3 b = pl.bitangent * pl.half_size.y;
    vec3 corners[4] = { c + t + b, c + t - b, c - t + b, c - t - b };
    vec3 mn = corners[0], mx = corners[0];
    for (i32 i = 1; i < 4; ++i) {
        mn = glm::min(mn, corners[i]);
        mx = glm::max(mx, corners[i]);
    }
    return { mn, mx };
}