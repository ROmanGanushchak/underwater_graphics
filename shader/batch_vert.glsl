#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;
layout (location = 3) in vec4 model1;
layout (location = 4) in vec4 model2;
layout (location = 5) in vec4 model3;
layout (location = 6) in vec4 model4;

out vec3 normal;
out vec2 uv;

uniform mat4 view;
uniform mat4 projection;

void main() {
    mat4 model = mat4(model1, model2, model3, model4);
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    
    uv = aTexCoords;
    normal = mat3(transpose(inverse(model))) * aNormal;
}
