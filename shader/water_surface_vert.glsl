#version 330 core
const float PI = 3.14159;
const int MAX_NUM_WAVES = 16;

// based on: https://jayconrod.com/posts/34/water-simulation-in-glsl

uniform float time;
uniform int numWaves;
uniform float amplitude[MAX_NUM_WAVES];
uniform float wavelength[MAX_NUM_WAVES];
uniform float speed[MAX_NUM_WAVES];
uniform vec2 direction[MAX_NUM_WAVES];

float _wave(int i, float x, float y) {
    float freq = 2*PI/wavelength[i];
    float phase = speed[i] * freq;
    float theta = dot(direction[i], vec2(x, y));
    return amplitude[i] * sin(theta * freq + time * phase);
}

float dWavedx(int i, float x, float y) {
    float freq = 2*PI/wavelength[i];
    float phase = speed[i] * freq;
    float theta = dot(direction[i], vec2(x, y));
    float A = amplitude[i] * direction[i].x * freq;
    return A * cos(theta * freq + time * phase);
}

float dWavedy(int i, float x, float y) {
    float freq = 2.0*PI/wavelength[i];
    float phase = speed[i] * freq;
    float theta = dot(direction[i], vec2(x, y));
    float A = amplitude[i] * direction[i].y * freq;
    return A * cos(theta * freq + time * phase);
}

float wave(float x, float y) {
    float height = 0.0;
    for (int i=0; i<numWaves; i++)
        height += _wave(i, x, y);
    return height;
}

vec3 waveNormal(float x, float y) {
    // computes vector product with formula for tangent vectors
    float dx = 0.0, dy = 0.0;
    for (int i=0; i<numWaves; i++) {
        dx += dWavedx(i, x, y);
        dy += dWavedy(i, x, y);
    }
    return normalize(vec3(-dx, 1.0, -dy));
    // return normalize(vec3(-dx, -dy, 1)); // darker, and more separable light reflextion
}

layout (location = 0) in vec2 aPos;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 cameraPos;

out vec3 normal;
out vec3 viewDir;

void main() {
    float h = wave(aPos.x, aPos.y);
    vec3 pos = vec3(aPos.x, h, aPos.y);

    mat3 normalMatrix = transpose(inverse(mat3(model)));
    normal = normalize(normalMatrix * waveNormal(aPos.x, aPos.y));
    // normal = normalize((model * vec4(N, 0.0)).xyz);
    // normal = waveNormal(aPos.x, aPos.y);
    vec3 FragPos = (model * vec4(pos, 1)).xyz;
    viewDir = cameraPos - FragPos;

    gl_Position = projection * view * model * vec4(pos, 1.0);
}