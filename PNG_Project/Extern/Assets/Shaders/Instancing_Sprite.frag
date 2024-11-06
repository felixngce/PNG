#version 450 core

layout (location=0) in vec3 vInterpColor;
layout (location =1) in vec2 TexCoord;
layout (location=0) out vec4 fFragColor;

uniform sampler2D instTex;

void main () {
	vec4 texColor = texture(instTex, TexCoord);
	fFragColor = texColor * vec4(vInterpColor, 1.0);
}