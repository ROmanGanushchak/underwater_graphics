#version 330 core
out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;
in vec3 Normal;

uniform sampler2D texture_diffuse1;

#define MAX_LIGHTS 256
uniform vec3 lightPos[MAX_LIGHTS];
uniform vec3 lightColor[MAX_LIGHTS];
uniform float lightStrength[MAX_LIGHTS];
uniform float lightDistance[MAX_LIGHTS];
uniform int numLights;

void main() {
    vec3 norm = normalize(Normal);
    vec3 result = vec3(0.0);
    
    for(int i = 0; i < numLights && i < MAX_LIGHTS; ++i) {
        vec3 lightDir = normalize(lightPos[i] - FragPos);
        
        float diff = max(dot(norm, lightDir), 0.0);
        
        float distance = length(lightPos[i] - FragPos);
        float attenuation = clamp(1.0 - distance / lightDistance[i], 0.0, 1.0);
        
        vec3 diffuse = diff * lightColor[i] * lightStrength[i] * attenuation;
        result += diffuse;
    }
    
    vec3 ambient = vec3(0.1);
    result += ambient;
    
    vec3 texColor = texture(texture_diffuse1, TexCoords).rgb;
    FragColor = vec4(result * texColor, 1.0);
}