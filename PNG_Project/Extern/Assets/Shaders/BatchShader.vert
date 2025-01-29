#version 450 core

layout(location = 0) in vec3 a_Position;  // Vertex position
layout(location = 1) in vec4 a_Color;     // Vertex color
layout(location = 2) in vec2 a_TexCoord;  // Texture coordinates
layout(location = 3) in float a_TexIndex; // Texture index

// Output to fragment shader
out vec4 v_Color;
out vec2 v_TexCoord;
flat out float v_TexIndex; // Ensure discrete values like texture index are not interpolated

void main() {
// pass data to fragmetn shader
    v_Color = a_Color;
    v_TexCoord = a_TexCoord;
    v_TexIndex = a_TexIndex;

    gl_Position = vec4(a_Position, 1.0);
}
