#pragma once
#include "GraphicsInclude.h"
#include "Window.h"
#include "Shader.h"


struct GLApp {
	static void init();
	static void update();
	static void draw();
	static void cleanup();

	struct GLModel {
		GLenum primitive_type;
		GLSLShader shdr_pgm; //which shader pgm to use
		GLuint     vaoid;    // handle to VAO
		GLuint     vbo_hdl;    // handle to VAO
		GLuint     idx_elem_cnt; // how many elements of primitive of type


		void setup_vao() {}
		void setup_shdrpgm() {}
		void draw() {}
		
	};

	static GLModel mdl;

	struct TranslationBuf {
		constexpr static int instance_count = 100;
		constexpr static float quad_scale = 0.1f;
		GLsizeiptr translationBufferSize = instance_count * sizeof(glm::vec4);
		GLuint translationBuffer = 0;
		std::vector<glm::vec4> position_scale;
		std::vector<glm::vec2> velocity;
		float boundaryRange = 0.95f; // -1.0 to 1.0 in x and y
	};
	static TranslationBuf tb;


};