#version 450 core

layout(location = 8) in vec2 aPos; // Vertex position
layout(location = 9) in vec3 aColor; // Instanced transformation
out vec3 color; // Output color

uniform mat4 projection; // Projection matrix
uniform mat4 model;

void main() {
    gl_Position = projection * model * vec4(aPos, 0.0, 1.0);
    color = aColor;
}