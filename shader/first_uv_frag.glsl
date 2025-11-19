#version 330 core
out vec4 FragColor;

in vec2 uv;
in float vSlope;

uniform sampler2D texture_diffuse1;
uniform sampler2D texture_diffuse2;

void main() {
    // float stoneFactor = 1 - clamp(vSlope, 0.0, 1.0);
    // stoneFactor = pow(stoneFactor, 0.1); // sharpen transition

    // vec3 sand = texture(texture_diffuse1, uv).rgb;
    // vec3 rock = texture(texture_diffuse2, uv).rgb;

    // float threshold = 0.75;
    // // vec3 finalColor = (vSlope > threshold)
    // //     ? sand
    // //     : rock;
    // vec3 finalColor = rock;

    // // vec3 finalColor = mix(sand, rock, stoneFactor);

    // FragColor = vec4(finalColor, 1.0);
    // // FragColor = vec4((vSlope + 1.0) * 0.5, 0, 0, 1);
    FragColor = texture(texture_diffuse1, uv);
}