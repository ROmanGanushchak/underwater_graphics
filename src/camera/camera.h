#pragma once
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "types.h"

class Camera {
private:
    f32 fov, ratio, near, far;
protected:
    f32 yaw = -90.0f;
    f32 pitch = 0.0f;
    vec3 front = vec3(0, 0, -1);
    vec3 up = vec3(0, 1, 0);
    vec3 get_direction(f32 yaw, f32 pitch);
public:
    f32 water_level = -100.0f;
    static const f32 PROJECTION_NONE;
    i32 keyboard[1024] = {};
    mat4 viewMatrix{1.0f};
    mat4 projectionMatrix{1.0f};

    u32 post_fbo = 0;
    u32 post_rbo = 0;
    u32 post_tex = 0;

    u32 depth_tex = 0;

    u32 quad_vao = 0;
    u32 quad_vbo = 0;

    vec3 position = vec3(0, 0, 1);

    f32 speed = 10;
    f32 sensitivity = 0.15;

    Camera(f32 fov = 45.0f, f32 ratio = 1.0f, f32 near = 0.1f, f32 far = 1000.0f)
        : fov(fov), ratio(ratio), near(near), far(far)
    {
        update_projection(fov, ratio, near, far);
        update(0);
    }

    virtual void update(f32 dt) {
        viewMatrix = glm::lookAt(position, position + front, up);
    }

    void update_projection(f32 _fov, f32 _ratio, f32 _near, f32 _far);
    void handle_rotate(f32 xoff, f32 yoff);
    void handle_move(f32 dt);

    vec3 get_front() const { return front; }
    vec3 get_up() const { return up; }
};