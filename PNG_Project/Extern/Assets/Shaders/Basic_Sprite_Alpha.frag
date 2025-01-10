#version 450 core
out vec4 FragColor;
in vec2 TexCoord;
uniform sampler2D instTex;
uniform float alpha;

void main()
{
	vec4 texColor = texture(instTex, TexCoord);
	FragColor = vec4(texColor.rgb, texColor.a * alpha);
}