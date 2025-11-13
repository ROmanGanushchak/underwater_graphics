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

#include <limits>

#include "Mesh_Assimp.h"
#include "types.h"
#include "window.h"
#include "mesh.h"
#include "camera/camera.h"
#include "terrain/terrain.h"
#include "objects/axis.h"
const u32 WIDTH = 912, HEIGHT = 628;

class MainWindow : public ppgso::Window {
private:
    f32 dt = 0;
    TerrainMesh terrain;
    Camera camera;
    Axis axis;
    ppgso::Shader program = {color_vert_glsl, color_frag_glsl};
    ppgso::Shader axis_shader = {axis_vert_glsl, axis_frag_glsl};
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
            static const std::vector<AttribLayout> layout = {
                (AttribLayout){0, 3, GL_FLOAT, GL_FALSE, (GLsizei)0, (size_t)0}};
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
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        program.use();
        program.setUniform("OverallColor", vec3(1, 1, 1));
        program.setUniform("ModelMatrix", mat4(1));
        program.setUniform("ViewMatrix", camera.viewMatrix);
        program.setUniform("ProjectionMatrix", camera.projectionMatrix);
        terrain.render();

        axis_shader.use();
        axis_shader.setUniform("ViewMatrix", camera.viewMatrix);
        axis_shader.setUniform("ProjectionMatrix", camera.projectionMatrix);
        axis_shader.setUniform("ModelMatrix", mat4(1));
        axis.render();
    }
private:
    void onKey(i32 key, i32 scanCode, i32 action, i32 mods) override {
        camera.keyboard[key] = action;
    }
};

i32 main() {
    assert(sizeof(glm::vec3) == 12);
    auto window = MainWindow{};
    while (window.pollEvents()) {}
    return EXIT_SUCCESS;
}
