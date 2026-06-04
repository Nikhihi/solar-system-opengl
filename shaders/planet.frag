#version 330 core
in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform sampler2D texture1;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform float ambientStrength;
uniform bool isEmissive;
uniform bool useFallbackColor;
uniform vec3 fallbackColor;

out vec4 FragColor;

void main() {
    vec4 texColor = texture(texture1, TexCoord);

    if (useFallbackColor) {
        texColor = vec4(fallbackColor, 1.0);
    }

    if (isEmissive) {
        FragColor = texColor;
        return;
    }

    // Ambient
    vec3 ambient = ambientStrength * lightColor;

    // Diffuse (Lambertian)
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    // Specular (Blinn-Phong)
    float specularStrength = 0.5;
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 32.0);
    vec3 specular = specularStrength * spec * lightColor;

    vec3 result = (ambient + diffuse + specular) * texColor.rgb;
    FragColor = vec4(result, texColor.a);
}
