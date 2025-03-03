#version 450 core
layout(location = 8) in vec2 aVertexPosition;
layout(location = 9) in vec2 aTexCoord;
out vec2 TexCoord;

uniform mat4 projection; // Projection matrix
uniform mat4 model; // Model matrix
uniform vec4 instTex;     // Texture coordinates for sprite sheet or normal texture

void main(){
vec4 transformedPosition = model * vec4(aVertexPosition, 0.0, 1.0);
gl_Position = projection * transformedPosition;

    TexCoord = mix(instTex.xy, instTex.zw, aTexCoord);  
}
