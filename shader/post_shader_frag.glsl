#version 330 core
out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D screenTex;

uniform bool is_underwater;

uniform float offset_x;
uniform float offset_y;

uniform sampler2D depthTex;

float cornerVignette(vec2 uv) {
    vec2 center = vec2(0.5, 0.5);

    vec2 d = uv - center;
    float dist2 = dot(d, d);

    float radius = 0.55;
    float softness = 0.25;

    float v = pow(clamp((radius - dist2) / softness, 0.0, 1.0), 3.0);

    float asym = 1.0 + 0.03 * sin(uv.y * 30.0);

    return v * asym;
}


float linearDepth(float d) {
    float z = d * 2.0 - 1.0;
    float near = 0.1;
    float far = 100.0;
    return (2.0 * near * far) / (far + near - z * (far - near));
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

    vec3 fogColor;
    float fogStart = 40.0;
    float fogEnd   = 90.0;

    if (is_underwater) {
        fogColor = vec3(0.25, 0.75, 0.95); // Underwater fog color
        fogStart /= 2;
        fogEnd /= 2;
    } else {
        fogColor = vec3(0.8, 0.85, 0.9); // Base fog color
    }

    float d = linearDepth(texture(depthTex, TexCoord).r);
    float f = clamp((d - fogStart) / (fogEnd - fogStart), 0.0, 1.0);

    result = mix(result, fogColor, f);

    FragColor = vec4(result + float(is_underwater) * water_filter, 1.0);
}