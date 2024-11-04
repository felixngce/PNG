 #version 450 core
        layout (location=8) in vec2 aVertexPosition;
        layout (location=9) in vec3 aVertexColor;
		struct xformObj {
			vec4 positionScale;  // (x, y, scaleX, scaleY)
			float rotation;      // Rotation in radians
			//vec3 color;          
			float r, g, b;       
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
			// Apply scaling to the local vertex position
			float scale_x = translations[gl_InstanceID].positionScale.z;
			float scale_y = translations[gl_InstanceID].positionScale.w;
			vec2 scaledPosition = vec2(aVertexPosition.x * scale_x, aVertexPosition.y * scale_y);

			// Apply rotation around the origin (local center)
			float rotation = translations[gl_InstanceID].rotation;
			float c = cos(rotation);
			float s = sin(rotation);
			mat2 rot = mat2(c, -s, s, c);
			vec2 rotatedPosition = rot * scaledPosition;

			// Apply translation to move the object to its final position
			float pos_x = rotatedPosition.x + translations[gl_InstanceID].positionScale.x;
			float pos_y = rotatedPosition.y + translations[gl_InstanceID].positionScale.y;

			// Final position in clip space
			gl_Position = projection * vec4(pos_x, pos_y, 0.0, 1.0);

			// Set color from the instance data
			float r = translations[gl_InstanceID].r;
			float g = translations[gl_InstanceID].g;
			float b = translations[gl_InstanceID].b;
			vColor = vec3(r, g, b);
        }