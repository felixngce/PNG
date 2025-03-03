#version 450 core
out vec4 FragColor;
in vec2 TexCoord;
uniform sampler2D instTexSampler;
uniform float alpha;

void main()
{
	vec4 texColor = texture(instTexSampler, TexCoord);
	FragColor = vec4(texColor.rgb, texColor.a * alpha);
}