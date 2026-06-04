#version 330 core
uniform vec3 orbitColor;

out vec4 FragColor;

void main() {
    FragColor = vec4(orbitColor, 1.0);
}
