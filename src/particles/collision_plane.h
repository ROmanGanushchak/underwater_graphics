#pragma once

#include "mesh/mesh.h"
#include "types.h"
#include "particle.h"
#include "bounding_box.h"



class CollisionPlane {
public:
    Vertex plane_vertices[4];
    vec3 normal;
    f32 d;
    vec3 center;
    vec3 tangent;
    vec3 bitangent;
    vec2 half_size;

    BoundingBoxAABB aabb;

    f32 restitution;

    CollisionPlane(const Vertex verts[4],f32 restitution) : restitution(restitution) {
        vec3 p0 = verts[0].pos; vec3 p1 = verts[1].pos; vec3 p2 = verts[2].pos; vec3 p3 = verts[3].pos;

        for (i32 i = 0; i<4; i++) plane_vertices[i] = verts[i];

        center = (p0 + p1 + p2 + p3) * 0.25f;

        vec3 edge1 = p1 - p0;
        vec3 edge2 = p3 - p0;

        tangent = glm::normalize(edge1);
        bitangent = glm::normalize(edge2);

        half_size.x = glm::length(edge1) * 0.5f;
        half_size.y = glm::length(edge2) * 0.5f;

        normal = glm::normalize(glm::cross(edge1, edge2));

        d = -glm::dot(normal, center);

        aabb = build_plane_aabb(*this);
    }
    
    bool is_colliding(vec3 P) const;
};

bool aabb_overlap_sphere(const BoundingBoxAABB& box, const vec3& center, f32 radius);
bool sphere_plane_pan_col(const CollisionPlane& pl, const vec3& pos, f32 radius, vec3& contactPoint, vec3& contactNormal, f32& penetration);