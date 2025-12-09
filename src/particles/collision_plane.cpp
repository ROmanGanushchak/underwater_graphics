#include "collision_plane.h"


bool CollisionPlane::is_colliding(vec3 P) const {

    for (int i = 0; i < 4; i++) {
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