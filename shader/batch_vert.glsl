#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;
layout (location = 3) in vec3 aTangent;
layout (location = 4) in vec3 aBitangent;
layout (location = 5) in vec4 model1;
layout (location = 6) in vec4 model2;
layout (location = 7) in vec4 model3;
layout (location = 8) in vec4 model4;

out vec2 TexCoords;
out vec3 FragPos;
out vec3 Normal;
out mat3 TBN;

uniform mat4 view;
uniform mat4 projection;
uniform bool isBumpMap;

void main() {
    mat4 model = mat4(model1, model2, model3, model4);
    vec4 worldPos = model * vec4(aPos, 1.0);
    FragPos = worldPos.xyz;
    gl_Position = projection * view * worldPos;
    
    TexCoords = aTexCoords;
    mat3 normalMatrix = mat3(transpose(inverse(model)));
    Normal = normalize(normalMatrix * aNormal);

    if (isBumpMap) {
        vec3 T = normalize(vec3(model * vec4(aTangent,   0.0)));
        vec3 B = normalize(vec3(model * vec4(aBitangent, 0.0)));
        vec3 N = normalize(vec3(model * vec4(aNormal,    0.0)));
        TBN = mat3(T, B, N);
        // vec3 T = normalize(normalMatrix * aTangent);
        // vec3 B = normalize(normalMatrix * aBitangent);
        // TBN = mat3(T, B, Normal);
    }
}
