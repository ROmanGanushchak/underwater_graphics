#pragma once

#include "types.h"


class CollisionPlane;

class BoundingBoxAABB {
public:
    vec3 min;
    vec3 max;
};


BoundingBoxAABB build_plane_aabb(const CollisionPlane& pl);