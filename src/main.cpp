#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/transform.hpp>
#include <ppgso/ppgso.h>

#include <shaders/color_vert_glsl.h>
#include <shaders/color_frag_glsl.h>

#include <limits>

#include "types.h"
#include "window.h"
#include "mesh.h"
#include "camera/camera.h"

const u32 WIDTH = 912, HEIGHT = 628;

const vec3 vertices[8] = {
    vec3(-0.5f, -0.5f, -1.0f),
    vec3( 0.5f, -0.5f, -1.0f),
    vec3( 0.5f,  0.5f, -1.0f),
    vec3(-0.5f,  0.5f, -0.5f),
    vec3(-0.5f, -0.5f,  0.5f),
    vec3( 0.5f, -0.5f,  0.5f),
    vec3( 0.5f,  0.5f,  0.5f),
    vec3(-0.5f,  0.5f,  0.5f)
};
const u32 indices[] = {
    0, 1, 2,
    3, 4, 5
};

class MainWindow : public ppgso::Window {
private:
    f32 dt = 0;
    static MeshBuffers mb;
    Camera camera;
    ppgso::Shader program = {color_vert_glsl, color_frag_glsl};
public:
    MainWindow() : 
        Window{"UWater", WIDTH, HEIGHT},
        camera()
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        glfwSetWindowUserPointer(window, &camera);
        glfwSetCursorPosCallback(window, on_mouse_move);
        static bool initialized = false;
        if (!initialized) {
            printf("Initialized\n");
            mb = MeshBuffers::create(vertices, sizeof(vertices), indices, sizeof(indices));
            initialized = true;
        }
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
        
        camera.handle_move(dt);
        camera.update();

        glClearColor(.1f,.1f,.1f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        // glEnable(GL_DEPTH_TEST);
        // glDepthFunc(GL_LESS);

        program.use();
        program.setUniform("OverallColor", (glm::vec3){1, 0, 0});
        program.setUniform("ModelMatrix", glm::mat4(1));
        program.setUniform("ViewMatrix", camera.viewMatrix);
        program.setUniform("ProjectionMatrix", camera.projectionMatrix);
        glBindVertexArray(mb.vao);
        glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(u32), GL_UNSIGNED_INT, 0);        
    }
private:
    void onKey(i32 key, i32 scanCode, i32 action, i32 mods) override {
        camera.keyboard[key] = action;
    }
};
MeshBuffers MainWindow::mb = {0, 0, 0};

i32 main() {
    assert(sizeof(glm::vec3) == 12);
    auto window = MainWindow{};
    while (window.pollEvents()) {}
    return EXIT_SUCCESS;
}
