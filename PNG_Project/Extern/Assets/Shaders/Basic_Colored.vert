#version 450 core

layout(location = 0) in vec2 aPos; // Vertex position
layout(location = 1) in mat4 instanceTransform; // Instanced transformation

uniform mat4 projection; // Projection matrix

void main() {
    gl_Position = projection * instanceTransform * vec4(aPos, 0.0, 1.0);
}