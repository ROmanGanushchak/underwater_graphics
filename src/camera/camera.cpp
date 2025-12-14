#include <GLFW/glfw3.h>
#include "camera.h"
#include <stdio.h>
const f32 Camera::PROJECTION_NONE = std::numeric_limits<f32>::min();

void Camera::update_projection(f32 _fov, f32 _ratio, f32 _near, f32 _far) {
    if (_fov != PROJECTION_NONE)
        fov = _fov;
    if (_ratio != PROJECTION_NONE)
        ratio = _ratio;
    if (_near != PROJECTION_NONE)
        near = _near;
    if (_far != PROJECTION_NONE)
        far = _far;
    projectionMatrix = glm::perspective(glm::radians(fov), ratio, near, far);
}

void Camera::handle_rotate(f32 xoff, f32 yoff) {
    xoff *= sensitivity;
    yoff *= sensitivity;
    
    yaw += xoff;
    pitch += yoff;
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;
    front = get_direction(yaw, pitch);
}

void Camera::handle_move(f32 dt) {
    if (keyboard[GLFW_KEY_W] == GLFW_PRESS || keyboard[GLFW_KEY_W] == GLFW_REPEAT)
        position += speed * front * dt;
    if (keyboard[GLFW_KEY_S] == GLFW_PRESS || keyboard[GLFW_KEY_S] == GLFW_REPEAT)
        position -= speed * front * dt;
    if (keyboard[GLFW_KEY_A] == GLFW_PRESS || keyboard[GLFW_KEY_A] == GLFW_REPEAT)
        position -= glm::normalize(glm::cross(front, up)) * speed * dt;
    if (keyboard[GLFW_KEY_D] == GLFW_PRESS || keyboard[GLFW_KEY_D] == GLFW_REPEAT)
        position += glm::normalize(glm::cross(front, up)) * speed * dt;
    if (keyboard[GLFW_KEY_SPACE] == GLFW_PRESS || keyboard[GLFW_KEY_D] == GLFW_REPEAT)
        position += vec3{0.0f, speed, 0.0f} * dt;
    if (keyboard[GLFW_KEY_LEFT_SHIFT] == GLFW_PRESS || keyboard[GLFW_KEY_D] == GLFW_REPEAT)
        position -= vec3{0.0f, speed, 0.0f} * dt;
    if (keyboard[GLFW_KEY_P] == GLFW_PRESS) {
        printf("Camera pos: [%.3f, %.3f, %.3f], front: [%.3f, %.3f, %.3f]\n",
            position.x, position.y, position.z,
            front.x, front.y, front.z
        );
    }
}

vec3 Camera::get_direction(f32 yaw, f32 pitch) {
    vec3 direction(
        cos(glm::radians(yaw)) * cos(glm::radians(pitch)),
        sin(glm::radians(pitch)),
        sin(glm::radians(yaw)) * cos(glm::radians(pitch))
    );
    return glm::normalize(direction);
}