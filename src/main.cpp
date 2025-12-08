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

        init_post_processing();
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

    void init_post_processing() {
        u32 post_fbo = 0, post_tex = 0, post_rbo = 0, depth_tex = 0;

        glGenFramebuffers(1, &post_fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, post_fbo);

        glGenTextures(1, &post_tex);
        glBindTexture(GL_TEXTURE_2D, post_tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, WIDTH, HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, post_tex, 0);
        
        
        glGenTextures(1, &depth_tex);
        glBindTexture(GL_TEXTURE_2D, depth_tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, WIDTH, HEIGHT, 0,
                    GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth_tex, 0);

        GLenum drawBuffers[1] = { GL_COLOR_ATTACHMENT0 };
        glDrawBuffers(1, drawBuffers);


        
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        camera->post_fbo = post_fbo;
        camera->post_rbo = post_rbo;
        camera->post_tex = post_tex;
        camera->depth_tex = depth_tex;

        u32 quad_vao = 0, quad_vbo = 0;
        float quadVertices[] = {
            // pos     // uv
            -1.0f, -1.0f,  0.0f, 0.0f,
            1.0f, -1.0f,  1.0f, 0.0f,
            1.0f,  1.0f,  1.0f, 1.0f,
            -1.0f, -1.0f,  0.0f, 0.0f,
            1.0f,  1.0f,  1.0f, 1.0f,
            -1.0f,  1.0f,  0.0f, 1.0f
        };

        glGenVertexArrays(1, &quad_vao);
        glGenBuffers(1, &quad_vbo);
        glBindVertexArray(quad_vao);

        glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

        glBindVertexArray(0);

        camera->quad_vao = quad_vao;
        camera->quad_vbo = quad_vbo;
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
