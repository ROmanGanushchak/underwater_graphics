#pragma once

#include "mesh/mesh.h"
#include "types.h"
#include "particle.h"

class CollisionPlane {
public:
    Vertex plane_vertices[4];
    vec3 normal;
    f32 d;

    CollisionPlane(const Vertex verts[4])
        : plane_vertices{ verts[0], verts[1], verts[2], verts[3] } {
            vec3 a = plane_vertices[0].pos;
            vec3 b = plane_vertices[1].pos;
            vec3 c = plane_vertices[2].pos;

            normal = glm::normalize(glm::cross(b - a, c - a));

            d = -glm::dot(normal, a);
        }
    
    bool is_colliding(vec3 P) const;
};