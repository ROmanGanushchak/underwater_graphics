#include <iostream>
#include <memory>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/transform.hpp>
#include <ppgso/ppgso.h>

#include <shaders/color_vert_glsl.h>
#include <shaders/color_frag_glsl.h>
#include <shaders/axis_frag_glsl.h>
#include <shaders/axis_vert_glsl.h>
#include <shaders/first_uv_frag_glsl.h>
#include <shaders/first_uv_vert_glsl.h>

#include <limits>

#include "types.h"
#include "window.h"
#include "mesh/model.h"
#include "camera/camera.h"
#include "camera/animated_camera.h"
#include "terrain/terrain.h"
#include "objects/axis.h"
#include "lights/light_source.h"
#include "lights/light_system.h"
#include "lights/directional_light.h"
#include "lights/spot_light.h"

#include <filesystem>

const u32 WIDTH = 912, HEIGHT = 628;

class MainWindow : public ppgso::Window {
private:
    TerrainMesh terrain;
    std::unique_ptr<Camera> camera;
    Axis axis;
    ppgso::Shader shader = {color_vert_glsl, color_frag_glsl};
    ppgso::Shader axis_shader = {axis_vert_glsl, axis_frag_glsl};
    ppgso::Shader backpack_shader = {first_uv_vert_glsl, first_uv_frag_glsl};
    Model backpack;
    LightSystem light_system;
    i32 cam_light_index;
    f32 dt = 0;
    bool cursor_lock = true;
public:
    MainWindow(std::vector<KeyFrame> frames) : 
        Window{"UWater", WIDTH, HEIGHT},
        backpack("backpack/backpack.obj"),
        light_system()
    {
        //light_system.add_light(LightSource{{0.0f, 0.0f, -1.5f}, {1.0f, 0.0f, 0.0f}, 1.0f, 5.0f});
        //light_system.add_light(LightSource{{0.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, 1.0f, 5.0f});
        //light_system.add_light(DirectionalLight{vec3{0.0f},vec3{1.0f}, {-0.5f, -1.0f, -0.5f}, 1.0f, 5.0f});
        cam_light_index = light_system.add_light(SpotLight{{0.0f, 0.0f, 3.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, -1.0f}, 1.0f, 1.0f, 30.0f});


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
        dt = (f32)(cur_time - time);
        time = cur_time;
        
        camera->handle_move(dt);
        camera->update(dt);


        // Make the main light follow the camera
        light_system.light_map.at(cam_light_index).position = camera->position;
        light_system.light_map.at(cam_light_index).set_direction(glm::normalize(camera->get_front()));
        

        glClearColor(.1f,.1f,.1f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        shader.use();
        shader.setUniform("OverallColor", vec3(1, 1, 1));
        shader.setUniform("ModelMatrix", mat4(1));
        shader.setUniform("ViewMatrix", camera->viewMatrix);
        shader.setUniform("ProjectionMatrix", camera->projectionMatrix);
        terrain.render();

        backpack_shader.use();
        backpack_shader.setUniform("model", mat4(1));
        backpack_shader.setUniform("view", camera->viewMatrix);
        backpack_shader.setUniform("projection", camera->projectionMatrix);

        light_system.apply(backpack_shader);

        backpack.render(backpack_shader);

        axis_shader.use();
        axis_shader.setUniform("ViewMatrix", camera->viewMatrix);
        axis_shader.setUniform("ProjectionMatrix", camera->projectionMatrix);
        axis_shader.setUniform("ModelMatrix", mat4(1));
        axis.render();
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
    KeyFrame(0, vec3(1, 0, 0), vec3(0, 0, 0)),
    KeyFrame(1, vec3(2, 1, 1), vec3(0, 1, 0)),
    KeyFrame(2, vec3(3, 2, 2), vec3(0, 1, 0)),
    KeyFrame(3, vec3(4, 3, 4), vec3(0, 1, 0)),
};

i32 main() {
    assert(sizeof(vec3) == 12);
    MainWindow window(frames);
    while (window.pollEvents()) {}
    return EXIT_SUCCESS;
}
