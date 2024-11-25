#version 450 core
out vec4 FragColor;
in vec2 TexCoord;
uniform sampler2D backgroundTexture;
uniform bool flipVertical; // New uniform to toggle flipping

void main()
{
	vec2 coords = TexCoord;
	if (flipVertical){
		coords.y = 1.0 - coords.y;
	}
	FragColor = texture(backgroundTexture, coords);
}