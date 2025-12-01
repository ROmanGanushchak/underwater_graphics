#version 330 core
in vec3 normal;
in vec3 viewDir;
out vec4 FragColor;

uniform samplerCube skybox;
uniform vec3 deepColor;
uniform vec3 shallowColor;

void main() {
    float dist = length(viewDir);
    vec3 N = normalize(normal);
    vec3 V = normalize(viewDir);

    float fres = pow(1.0 - max(dot(N, V), 0.0), 3.0);
    vec3 reflection = texture(skybox, reflect(-V, N)).rgb;

    float facing = clamp(N.y, 0.0, 1.0);
    vec3 waterBase = mix(deepColor, shallowColor, facing);

    vec3 final = mix(waterBase, reflection, fres*0.6);
    float alpha = smoothstep(0.0, 8.0, dist);
    FragColor = vec4(final, max(0.2, alpha));
}
