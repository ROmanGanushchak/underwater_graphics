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

const u32 WIDTH = 1900, HEIGHT = 1060;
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
        f32 quadVertices[] = {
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
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(f32), (void*)0);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(f32), (void*)(2 * sizeof(f32)));

        glBindVertexArray(0);

        camera->quad_vao = quad_vao;
        camera->quad_vbo = quad_vbo;
    }
};

const std::vector<KeyFrame> frames = {
KeyFrame(0, vec3(9.977, 8.255, 11.565), vec3(9.993, 8.266, 12.565)),
KeyFrame(5, vec3(9.977, 8.255, 11.565), vec3(9.993, 8.266, 12.565)),
KeyFrame(10, vec3(9.977, 8.255, 11.565), vec3(9.993, 8.266, 12.565)),
KeyFrame(15, vec3(11.735, 10.71, 23.115), vec3(11.135, 10.544, 23.897)),
KeyFrame(20, vec3(6.289, 17.77, 36.523), vec3(5.962, 17.320999999999998, 35.691)),
KeyFrame(25, vec3(-18.268, 25.827, 38.37), vec3(-17.726, 25.364, 37.668)),
KeyFrame(30, vec3(-30.927, 10.096, 1.879), vec3(-29.954, 9.866, 1.848)),
KeyFrame(35, vec3(-12.497, -2.631, -11.148), vec3(-12.014, -3.343, -10.639)),
KeyFrame(40, vec3(20.23, -34.049, 19.377), vec3(19.703, -34.759, 18.91)),
KeyFrame(45, vec3(8.528, -47.457, 20.027), vec3(8.450000000000001, -47.74, 19.071)),
KeyFrame(50, vec3(8.528, -47.457, 20.027), vec3(8.450000000000001, -47.74, 19.071)),
KeyFrame(55, vec3(-22.042, -46.44, 21.556), vec3(-22.586000000000002, -46.705999999999996, 20.76)),
KeyFrame(60, vec3(-32.159, -48.392, 54.86), vec3(-32.24, -48.660000000000004, 55.82)),
KeyFrame(65, vec3(-20.179, -55.417, 78.413), vec3(-20.221, -55.752, 79.354)),
KeyFrame(70, vec3(-2.866, -54.519, 105.047), vec3(-3.3120000000000003, -54.68, 105.928)),
KeyFrame(75, vec3(3.273, -54.919, 102.548), vec3(4.135, -54.687, 102.999)),
KeyFrame(80, vec3(3.273, -54.919, 102.548), vec3(4.135, -54.687, 102.999)),
KeyFrame(85, vec3(27.723, -54.728, 110.497), vec3(28.61, -55.103, 110.767)),
KeyFrame(90, vec3(61.214, -51.848, 116.467), vec3(62.198, -51.923, 116.626)),
KeyFrame(95, vec3(97.219, -39.417, 116.331), vec3(97.848, -38.706, 116.01700000000001)),
KeyFrame(100, vec3(108.516, -12.926, 107.603), vec3(109.03200000000001, -12.107, 107.35199999999999)),
KeyFrame(105, vec3(111.926, -9.3, 108.999), vec3(112.58500000000001, -8.600000000000001, 109.274)),
KeyFrame(110, vec3(125.072, 9.792, 107.663), vec3(125.616, 10.626999999999999, 107.577)),
KeyFrame(115, vec3(129.026, 15.863, 107.037), vec3(128.424, 15.618, 106.277))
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