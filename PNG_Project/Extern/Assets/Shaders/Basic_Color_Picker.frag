#version 450 core

out vec4 FragColor;    // Final output color

in vec2 TexCoord;      // Texture coordinates (not used in color picking)
uniform vec3 objectColor;  // The precomputed color from the application (objectID)

void main() {
    // Simply use the color passed from the application (the encoded objectID)
    FragColor = vec4(objectColor, 1.0);  // Output the color with alpha = 1
    //FragColor = texture(instTex, TexCoord);

}