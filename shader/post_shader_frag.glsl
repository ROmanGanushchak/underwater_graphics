#version 330 core
out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D screenTex;

uniform bool is_underwater;

uniform float offset_x;
uniform float offset_y;


float cornerVignette(vec2 uv) {
    vec2 center = vec2(0.5, 0.5);
    float dist = distance(uv, center);
    float inner_radius = 0.2;
    float outer_radius = 0.75;
    return smoothstep(outer_radius, inner_radius, dist);
}

void main() {
    vec4 temp = texture(screenTex, TexCoord);
    vec3 result = temp.rgb;
    float alpha = temp.a;

    if (is_underwater) {
        float kernel[25] = float[](
            1,  4,  6,  4,  1,
            4, 16, 24, 16,  4,
            6, 24, 36, 24,  6,
            4, 16, 24, 16,  4,
            1,  4,  6,  4,  1
        );

        vec2 offsets[25];

        int index = 0;
        for (int y = -2; y <= 2; y++) {
            for (int x = -2; x <= 2; x++) {
                offsets[index] = vec2(float(x) * offset_x,
                                    float(y) * offset_y);
                index++;
            }
        }

        result = vec3(0.0);
        for (int i = 0; i < 25; i++) {
            result += texture(screenTex, TexCoord + offsets[i]).rgb * kernel[i];
        }

        result /= 256.0;
    }

    if(is_underwater) {
        result *= cornerVignette(TexCoord);
    }

    vec3 water_filter = vec3(0.0, 0.0, 0.3);

    FragColor = vec4(result + float(is_underwater) * water_filter, 1.0);
}