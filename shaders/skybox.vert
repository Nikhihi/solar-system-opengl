#version 330 core
layout(location = 0) in vec3 aPos;

uniform mat4 view;
uniform mat4 projection;

out vec3 TexCoord;

void main() {
    // 移除 view 矩阵的平移分量，天空盒始终围绕摄像机
    mat4 viewNoTranslate = mat4(mat3(view));
    vec4 pos = projection * viewNoTranslate * vec4(aPos, 1.0);
    // 确保天空盒渲染在最远深度
    gl_Position = pos.xyww;
    TexCoord = aPos;
}
