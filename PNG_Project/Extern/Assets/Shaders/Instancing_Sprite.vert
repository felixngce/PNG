 #version 450 core
    layout (location=8) in vec2 aVertexPosition;
	layout (location=9) in vec2 aTexCoord;
	//layout (location=1) in vec2 aTexCoord;
	//out vec2 TexCoord;
	struct xformObj {
		mat4 transform;      // 3x3 transformation matrix       
		float r, g, b;    
		//int textureID;
	};
	layout(std430, binding = 0) buffer TranslationBuffer {

		xformObj translations[];
	};
		

    layout (location=0) out vec3 vColor;
	uniform int maxInstance;  // Maximum number of instances to process
	uniform mat4 projection;  // Projection matrix

    void main() {
		if (gl_InstanceID >= maxInstance) {
			gl_Position = vec4(0.0);  // Set to a default position
			return;
		}
		// Apply the transformation using the mat3
		vec4 transformedPosition = translations[gl_InstanceID].transform * vec4(aVertexPosition,0.0, 1.0);

		// Final position in clip space, including the translation to (pos_x, pos_y)
		gl_Position = projection * transformedPosition;

		// Set color from the instance data
		vColor = vec3(translations[gl_InstanceID].r, translations[gl_InstanceID].g, translations[gl_InstanceID].b);

		//TexCoord = aTexCoord;
    }