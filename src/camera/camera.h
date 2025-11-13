#pragma once
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/transform.hpp>

#include "ppgso.h"
#include "../types.h"

class Camera {
private:
    f32 yaw = -90.0f;
    f32 pitch = 0.0f;
    vec3 front = vec3(0, 0, -1);
    vec3 up = vec3(0, 1, 0);
public:
    i32 keyboard[1024] = {};
    mat4 viewMatrix{1.0f};
    mat4 projectionMatrix{1.0f};

    vec3 position = vec3(0, 0, 1);

    f32 speed = 0.0015;
    f32 sensitivity = 0.15;

    Camera(f32 fov = 45.0f, f32 ratio = 1.0f, f32 near = 0.1f, f32 far = 10.0f) {
        projectionMatrix = glm::perspective(glm::radians(fov), ratio, near, far);
        update();
    }

    void update() {
        viewMatrix = glm::lookAt(position, position + front, up);
    }

    void handle_rotate(f32 xoff, f32 yoff) {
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

    void handle_move(f32 dt) {
        if (keyboard[GLFW_KEY_W] == GLFW_PRESS || keyboard[GLFW_KEY_W] == GLFW_REPEAT)
            position += speed * front;
        if (keyboard[GLFW_KEY_S] == GLFW_PRESS || keyboard[GLFW_KEY_S] == GLFW_REPEAT)
            position -= speed * front;
        if (keyboard[GLFW_KEY_A] == GLFW_PRESS || keyboard[GLFW_KEY_A] == GLFW_REPEAT)
            position -= glm::normalize(glm::cross(front, up)) * speed;
        if (keyboard[GLFW_KEY_D] == GLFW_PRESS || keyboard[GLFW_KEY_D] == GLFW_REPEAT)
            position += glm::normalize(glm::cross(front, up)) * speed;
    }
private:
    vec3 get_direction(f32 yaw, f32 pitch) {
        vec3 direction(
            cos(glm::radians(yaw)) * cos(glm::radians(pitch)),
            sin(glm::radians(pitch)),
            sin(glm::radians(yaw)) * cos(glm::radians(pitch))
        );
        return glm::normalize(direction);
    }
};