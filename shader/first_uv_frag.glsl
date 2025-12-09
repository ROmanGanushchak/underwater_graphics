#version 330 core
out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;
in vec3 Normal;
in mat3 TBN;

uniform sampler2D texture_diffuse1;
uniform sampler2D texture_normal1;

#define MAX_LIGHTS 24
uniform vec3 lightPos[MAX_LIGHTS];
uniform vec3 lightColor[MAX_LIGHTS];
uniform vec3 lightSourceDir[MAX_LIGHTS];
uniform float lightStrength[MAX_LIGHTS];
uniform float lightDistance[MAX_LIGHTS];
uniform int lightType[MAX_LIGHTS]; // 0 for point light, 1 for directional, 2 for spot light
uniform float spotInnerCutoff[MAX_LIGHTS]; // in radians or cos(angle)
uniform float spotOuterCutoff[MAX_LIGHTS]; // radians or cos()
uniform int numLights;
uniform vec3 viewPos;
uniform float materialShininess;
uniform float materialSpecStr;

// Shadow uniforms
uniform sampler2D shadowMap[MAX_LIGHTS];
uniform mat4 lightSpaceMatrix[MAX_LIGHTS];
uniform bool castsShadows[MAX_LIGHTS];


uniform bool isBumpMap;

// for non texture meshes
uniform bool useTexture;
uniform vec4 materialColor;

void main() {
    vec3 norm = isBumpMap
        ? normalize(TBN * (texture(texture_normal1, TexCoords).rgb * 2.0 - 1.0))
        : normalize(Normal);

    vec3 result = vec3(0.0);

    vec3 viewDir = normalize(viewPos - FragPos);

    for (int i = 0; i < numLights && i < MAX_LIGHTS; ++i) {

        vec4 lightSpacePos = lightSpaceMatrix[i] * vec4(FragPos, 1.0);
        vec3 projCoords = lightSpacePos.xyz / lightSpacePos.w;
        projCoords = projCoords * 0.5 + 0.5; 
        
        float closestDepth;

        // THIS IS INCREDIBLY STUPID, THANK GOD I DON'T HAVE TO WRITE THIS MANUALLY BECAUSE PYTHON EXISTS

        if (i == 0) closestDepth = texture(shadowMap[0], projCoords.xy).r;
        else if (i == 1) closestDepth = texture(shadowMap[1], projCoords.xy).r;
        else if (i == 2) closestDepth = texture(shadowMap[2], projCoords.xy).r;
        else if (i == 3) closestDepth = texture(shadowMap[3], projCoords.xy).r;
        else if (i == 4) closestDepth = texture(shadowMap[4], projCoords.xy).r;
        else if (i == 5) closestDepth = texture(shadowMap[5], projCoords.xy).r;
        else if (i == 6) closestDepth = texture(shadowMap[6], projCoords.xy).r;
        else if (i == 7) closestDepth = texture(shadowMap[7], projCoords.xy).r;
        else if (i == 8) closestDepth = texture(shadowMap[8], projCoords.xy).r;
        else if (i == 9) closestDepth = texture(shadowMap[9], projCoords.xy).r;
        else if (i == 10) closestDepth = texture(shadowMap[10], projCoords.xy).r;
        else if (i == 11) closestDepth = texture(shadowMap[11], projCoords.xy).r;
        else if (i == 12) closestDepth = texture(shadowMap[12], projCoords.xy).r;
        else if (i == 13) closestDepth = texture(shadowMap[13], projCoords.xy).r;
        else if (i == 14) closestDepth = texture(shadowMap[14], projCoords.xy).r;
        else if (i == 15) closestDepth = texture(shadowMap[15], projCoords.xy).r;
        else if (i == 16) closestDepth = texture(shadowMap[16], projCoords.xy).r;
        else if (i == 17) closestDepth = texture(shadowMap[17], projCoords.xy).r;
        else if (i == 18) closestDepth = texture(shadowMap[18], projCoords.xy).r;
        else if (i == 19) closestDepth = texture(shadowMap[19], projCoords.xy).r;
        else if (i == 20) closestDepth = texture(shadowMap[20], projCoords.xy).r;
        else if (i == 21) closestDepth = texture(shadowMap[21], projCoords.xy).r;
        else if (i == 22) closestDepth = texture(shadowMap[22], projCoords.xy).r;
        else if (i == 23) closestDepth = texture(shadowMap[23], projCoords.xy).r;

        float shadow = 0.0;
        if (lightType[i] != 0 &&
            castsShadows[i] &&
            projCoords.x >= 0.0 && projCoords.x <= 1.0 &&
            projCoords.y >= 0.0 && projCoords.y <= 1.0 &&
            projCoords.z <= 1.0)
        {
            vec2 texelSize = 1.0 / vec2(4096.0, 4096.0);
            float currentDepth = projCoords.z;
            
            shadow = (currentDepth - 0.005 > closestDepth) ? 1.0 : 0.0;
        }

        vec3 diffuse = vec3(0.0);
        vec3 specular = vec3(0.0);

        if (lightType[i] == 0) {
            vec3 lightDir = normalize(lightPos[i] - FragPos);
            float diff = max(dot(norm, lightDir), 0.0);

            float distance = length(lightPos[i] - FragPos);
            float attenuation = clamp(1.0 - distance / lightDistance[i], 0.0, 1.0);

            diffuse = diff * lightColor[i] * lightStrength[i] * attenuation;

            vec3 halfwayDir = normalize(lightDir + viewDir);
            float spec = pow(max(dot(norm, halfwayDir), 0.0), materialShininess);
            specular = materialSpecStr * spec * lightColor[i] * lightStrength[i] * attenuation;

        } else if (lightType[i] == 1) {
            vec3 lightDir = normalize(-lightSourceDir[i]);
            float diff = max(dot(norm, lightDir), 0.0);
            diffuse = diff * lightColor[i] * lightStrength[i];

            vec3 halfwayDir = normalize(lightDir + viewDir);
            float spec = pow(max(dot(norm, halfwayDir), 0.0), materialShininess);
            specular = materialSpecStr * spec * lightColor[i] * lightStrength[i];

        }
        else if (lightType[i] == 2) {
            vec3 toFrag = FragPos - lightPos[i];
            float distance = length(toFrag);

            vec3 lightDirNorm = normalize(-lightSourceDir[i]);
            vec3 fragDirNorm = normalize(toFrag);

            float theta = dot(fragDirNorm, lightDirNorm);

            float epsilon = spotInnerCutoff[i] - spotOuterCutoff[i];
            float intensity = clamp((theta - spotOuterCutoff[i]) / epsilon, 0.0, 1.0);

            float diff = max(dot(norm, -fragDirNorm), 0.0);
            float attenuation = clamp(1.0 - distance / lightDistance[i], 0.0, 1.0);

            diffuse = diff * lightColor[i] * lightStrength[i] * attenuation * intensity;

            vec3 lightDir = -fragDirNorm;
            vec3 halfwayDir = normalize(lightDir + viewDir);
            float spec = pow(max(dot(norm, halfwayDir), 0.0), materialShininess);
            specular = materialSpecStr * spec * lightColor[i] * lightStrength[i] * attenuation * intensity;
        }

        diffuse *= (1.0 - shadow);
        specular *= (1.0 - shadow);
        
        result += diffuse + specular;
    }
    
    result += vec3(0.1);
    
    vec3 tex;
    float finalAlpha = materialColor.a;

    if (useTexture) {
        vec4 t = texture(texture_diffuse1, TexCoords);
        tex = t.rgb;
        if (t.a != 1.0) finalAlpha = t.a;
    } else {
        tex = materialColor.rgb;
    }

    FragColor = vec4(result * tex, finalAlpha);
}