#include <cassert>
#include <memory>
#include <limits>
#include <chrono>
#include <thread>
#include <utility>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/transform.hpp>

#include <shaders/axis_frag_glsl.h>
#include <shaders/axis_vert_glsl.h>
#include <shaders/first_uv_frag_glsl.h>
#include <shaders/first_uv_vert_glsl.h>
#include <shaders/batch_vert_glsl.h>

#include <ppgso/ppgso.h>
#include "window.h"

#include "camera/camera.h"
#include "camera/animated_camera.h"
#include "scene.h"
#include "types.h"

const u32 WIDTH = 912, HEIGHT = 628;
const f64 MAX_FPS = 128;
const f64 TARGET_FRAME_TIME = 1.0 / MAX_FPS;

class MainWindow : public ppgso::Window {
private:
    Scene scene;
    std::unique_ptr<Camera> camera;
    bool cursor_lock = true;
public:
    MainWindow(std::vector<KeyFrame> frames) : 
        Window{"UWater", WIDTH, HEIGHT} 
    {
        if (frames.size())
            camera = std::make_unique<AnimatedCamera>(frames);
        else 
            camera = std::make_unique<Camera>();
        
        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
        glfwSetWindowUserPointer(window, camera.get());
        glfwSetCursorPosCallback(window, on_mouse_move);
        toggle_cursor();
    }

    static void on_mouse_move(GLFWwindow* window, f64 xpos, f64 ypos) {
        const f64 NONE_LAST_POSITION = std::numeric_limits<f64>::max();
        static f64 last_x = NONE_LAST_POSITION, last_y = NONE_LAST_POSITION;
        if (last_x == NONE_LAST_POSITION && last_y == NONE_LAST_POSITION) {
            last_x = xpos;
            last_y = ypos;
            return;
        }
        f32 xoff = xpos - last_x, yoff = last_y - ypos;
        auto* cam = static_cast<Camera*>(glfwGetWindowUserPointer(window));
        cam->handle_rotate(xoff, yoff);
        last_x = xpos;
        last_y = ypos;
    }

    void onIdle() override {
        static f64 time = glfwGetTime();
        f64 cur_time = glfwGetTime();
        f32 dt = (f32)(cur_time - time);
        time = cur_time;
        
        camera->handle_move(dt);
        camera->update(dt);
        
        scene.update(*camera, dt);
        scene.render(*camera);
    }
private:
    void onKey(i32 key, i32 scanCode, i32 action, i32 mods) override {
        camera->keyboard[key] = action;
        if (key == GLFW_KEY_F1 && action == GLFW_PRESS) {
            cursor_lock = !cursor_lock;
            toggle_cursor();
        }
    }

    void onRefresh() override {
        i32 w, h;
        glfwGetWindowSize(window, &w, &h);
        glViewport(0, 0, w, h);
        const auto none = Camera::PROJECTION_NONE;
        camera->update_projection(none, (f32)w/h, none, none);
        width = w;
        height = h;
    }

    void toggle_cursor() {
        glfwSetInputMode(window, GLFW_CURSOR,
            cursor_lock ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }
};

const std::vector<KeyFrame> frames = {
    // KeyFrame(0, vec3(1, 0, 0), vec3(0, 0, 0)),
    // KeyFrame(1, vec3(2, 1, 1), vec3(0, 1, 0)),
    // KeyFrame(2, vec3(3, 2, 2), vec3(0, 1, 0)),
    // KeyFrame(3, vec3(4, 3, 4), vec3(0, 1, 0)),
};

i32 main() {
    assert(sizeof(vec3) == 12);
    MainWindow window(frames);
    while (1) {
        auto frame_start = std::chrono::high_resolution_clock::now();
        if (!window.pollEvents()) break;
        
        std::chrono::duration<f64> time_used = std::chrono::high_resolution_clock::now() - frame_start;
        f64 sleep_time = TARGET_FRAME_TIME - time_used.count();
        if (sleep_time > 0)
            std::this_thread::sleep_for(std::chrono::duration<f64>(sleep_time));
    }
    return EXIT_SUCCESS;
}
