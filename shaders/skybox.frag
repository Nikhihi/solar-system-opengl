#version 330 core
in vec3 TexCoord;

uniform sampler2D skyboxTex;

out vec4 FragColor;

void main() {
    // 将立方体表面坐标转换为等距矩形纹理坐标
    vec3 dir = normalize(TexCoord);
    float u = 0.5 + atan(dir.z, dir.x) / (2.0 * 3.14159265);
    float v = 0.5 - asin(dir.y) / 3.14159265;
    FragColor = texture(skyboxTex, vec2(u, v));
}
