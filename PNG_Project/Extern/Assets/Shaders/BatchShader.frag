#version 450 core

layout (location = 0) out vec4 o_Color;

in vec4 v_Color;
in vec2 v_TexCoord;
in float v_TexIndex;

uniform sampler2D u_Textures[32];

void main(){
	int index = int(v_TexIndex);
	vec4 texColor = vec4(1.0); // Default white color for no texture

	if (index > 0 && index < 32) {
        texColor = texture(u_Textures[index], v_TexCoord);
		o_Color = texColor;
    }

	if (index > 26){
		o_Color = vec4(v_Color.rgb, texColor.r * v_Color.a);
	}

	//o_Color = texture(u_Textures[index], v_TexCoord) * texColor;
	
}