
////////////////////////
/*
this file is just for physics to draw
shape. will omit after
*/
///////////////////////

#include "Drawing.h"

#include "Matrix3x3.h"
#include "ext/matrix_transform.hpp"
#include "gtc/matrix_transform.hpp"
#include "Vector2D.h"

#include "GraphicsInclude.h"

namespace
{
	struct Mesh
	{
		GLuint vao;
		GLuint vbo;
		GLuint ebo;
		GLuint idx_count;
	};

	struct Shader
	{
		GLuint id;
		GLuint vert_id;
		GLuint frag_id;
	};

	Mesh box;
	Mesh circle;
	Shader col_shader;

	// View to clip space.
	// Also known as projection matrix.
	// Does orthogonal projection.
	// https://www.songho.ca/opengl/gl_projectionmatrix.html
	glm::mat4 view_to_hclip{
		1.0f / 8.75f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f/ 5.0f, 0.0f, 0.0f,
		0.0f, 0.0f, -0.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
	};

	char const* vert_col_shader[]
	{
		R"(
			#version 460 core
    
			layout (location = 0) in vec2 aVertexPosition;
			layout (location = 0) out vec3 vColor;

			uniform vec3 _color;
			uniform mat4 _object_to_hclip;

			void main()
			{
				gl_Position = _object_to_hclip * vec4(aVertexPosition, 0.0f, 1.0f);
				vColor = _color;
		    }
		)"
	};

	char const* frag_col_shader[]
	{
		R"(
			#version 460 core

			layout (location = 0) in vec3 vColor;
			layout (location = 0) out vec4 outColor;

			void main()
			{
				outColor = vec4(vColor, 1.0f);
			}
		)"
	};
}

void png::Renderer::Init()
{
	// Create box mesh.
	{
		Vector2DType pos[4]
		{
			Vector2DType{ -0.5f, 0.5f },
			Vector2DType{ -0.5f, -0.5f },
			Vector2DType{ 0.5f, -0.5f },
			Vector2DType{ 0.5f, 0.5f }
		};
		Vector2DType uv[4]
		{
			Vector2DType{ 0.0f, 1.0f },
			Vector2DType{ 0.0f, 0.0f },
			Vector2DType{ 1.0f, 0.0f },
			Vector2DType{ 1.0f, 1.0f }
		};
		constexpr unsigned short idx[6]{ 0, 1, 2, 2, 3, 0 };

		box.idx_count = 6;

		glCreateBuffers(1, &box.vbo);
		glNamedBufferStorage(box.vbo, 8 * sizeof(Vector2DType), nullptr, GL_DYNAMIC_STORAGE_BIT);
		glNamedBufferSubData(box.vbo, 0, 4 * sizeof(Vector2DType), pos);
		glNamedBufferSubData(box.vbo, 4 * sizeof(Vector2DType), 4 * sizeof(Vector2DType), uv);

		glCreateBuffers(1, &box.ebo);
		glNamedBufferStorage(box.ebo, 6 * sizeof(unsigned short), idx, 0);

		glCreateVertexArrays(1, &box.vao);
		glEnableVertexArrayAttrib(box.vao, 0);
		glVertexArrayVertexBuffer(box.vao, 0, box.vbo, 0, sizeof(Vector2DType));
		glVertexArrayAttribFormat(box.vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(box.vao, 0, 0);

		glEnableVertexArrayAttrib(box.vao, 1);
		glVertexArrayVertexBuffer(box.vao, 1, box.vbo, 4 * sizeof(Vector2DType), sizeof(Vector2DType));
		glVertexArrayAttribFormat(box.vao, 1, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(box.vao, 1, 1);

		glVertexArrayElementBuffer(box.vao, box.ebo);
	}

	// Create circle mesh.
	{
		Vector2DType pos[17]
		{
			Vector2DType{ -0.461940f, 0.191341f },
			Vector2DType{ -0.353554f, 0.353553f },
			Vector2DType{ -0.191342f, 0.461940f },
			Vector2DType{ 0.0f, 0.5f },
			Vector2DType{ 0.191341f, 0.461940f },
			Vector2DType{ 0.353553f, 0.353554f },
			Vector2DType{ 0.461940f, 0.191342f },
			Vector2DType{ 0.5f, 0.0f },
			Vector2DType{ 0.461940f, -0.191342f },
			Vector2DType{ 0.353553f, -0.353553f },
			Vector2DType{ 0.191342f, -0.461940f },
			Vector2DType{ 0.0f, -0.5f },
			Vector2DType{ -0.191342f, -0.461940f },
			Vector2DType{ -0.353553f, -0.353553f },
			Vector2DType{ -0.461940f, -0.191342f },
			Vector2DType{ -0.5f, 0.0f },
			Vector2DType{ 0.0f, 0.0f }
		};

		unsigned short idx[48]
		{
			0, 1, 16,
			1, 2, 16,
			2, 3, 16,
			3, 4, 16,
			4, 5, 16,
			5, 6, 16,
			6, 7, 16,
			7, 8, 16,
			8, 9, 16,
			9, 10, 16,
			10, 11, 16,
			11, 12, 16,
			12, 13, 16,
			13, 14, 16,
			14, 15, 16,
			15, 0, 16,
		};

		circle.idx_count = 48;

		glCreateBuffers(1, &circle.vbo);
		glNamedBufferStorage(circle.vbo, 17 * sizeof(Vector2DType), pos, 0);

		glCreateBuffers(1, &circle.ebo);
		glNamedBufferStorage(circle.ebo, 48 * sizeof(unsigned short), idx, 0);

		glCreateVertexArrays(1, &circle.vao);
		glEnableVertexArrayAttrib(circle.vao, 0);
		glVertexArrayVertexBuffer(circle.vao, 0, circle.vbo, 0, sizeof(Vector2DType));
		glVertexArrayAttribFormat(circle.vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(circle.vao, 0, 0);

		glVertexArrayElementBuffer(circle.vao, circle.ebo);
	}

	// Compile shaders.
	{
		col_shader.id = glCreateProgram();
		col_shader.vert_id = glCreateShader(GL_VERTEX_SHADER);
		col_shader.frag_id = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(col_shader.vert_id, 1, vert_col_shader, nullptr);
		glCompileShader(col_shader.vert_id);

		glShaderSource(col_shader.frag_id, 1, frag_col_shader, nullptr);
		glCompileShader(col_shader.frag_id);

		glAttachShader(col_shader.id, col_shader.vert_id);

		glAttachShader(col_shader.id, col_shader.frag_id);
		glLinkProgram(col_shader.id);
	}

	view_to_hclip = glm::ortho(-4.0f, 4.0f, -2.25f, 2.25f);
}

void png::Renderer::Shutdown()
{
	// Clean up shader.
	{
		glUseProgram(0);
		glDeleteProgram(col_shader.id);
		glDeleteShader(col_shader.vert_id);
		glDeleteShader(col_shader.frag_id);
	}

	glBindVertexArray(0);

	// Clean up box mesh.
	{
		glDeleteVertexArrays(1, &box.vao);
		glInvalidateBufferData(box.vbo);
		glInvalidateBufferData(box.ebo);
		glDeleteBuffers(1, &box.vbo);
		glDeleteBuffers(1, &box.ebo);
	}

	// Clean up circle mesh.
	{
		glDeleteVertexArrays(1, &circle.vao);
		glInvalidateBufferData(circle.vbo);
		glInvalidateBufferData(circle.ebo);
		glDeleteBuffers(1, &circle.vbo);
		glDeleteBuffers(1, &circle.ebo);
	}
}

void png::Renderer::SetClearColor(float r, float g, float b)
{
	glClearColor(r, g, b, 1.0f);
}

void png::Renderer::ClearColorBuffer()
{
	glClear(GL_COLOR_BUFFER_BIT);
}

void png::Renderer::DrawSquare(Vector2DType pos, float rot, Vector2DType scale, float r, float g, float b)
{
	glm::mat4 object_to_world{ 1.0f };

	{
		glm::mat4 translate{
			1.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 1.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			pos.getX(), pos.getY(), 0.0f, 1.0f
		};

		float const sin{ std::sinf(rot) };
		float const cos{ std::cosf(rot) };
		glm::mat4 rotate{
			cos, sin, 0.0f, 0.0f,
			-sin, cos, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f
		};

		glm::mat4 scaling{
			scale.getX(), 0.0f, 0.0f, 0.0f,
			0.0f, scale.getY(), 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f
		};

		object_to_world = translate * rotate * scaling;
	}
	
	glm::mat4 object_to_hclip = view_to_hclip * object_to_world;

	glUseProgram(col_shader.id);
	glBindVertexArray(box.vao);

	GLint loc{ glGetUniformLocation(col_shader.id, "_color") };
	if (loc >= 0)
	{
		float color[]{ r, g, b };
		glUniform3fv(loc, 1, color);
	}

	loc = glGetUniformLocation(col_shader.id, "_object_to_hclip");
	if (loc >= 0)
	{
		glUniformMatrix4fv(loc, 1, GL_FALSE, &object_to_hclip[0][0]);
	}
	glDrawElementsInstanced(GL_TRIANGLES, static_cast<GLsizei>(box.idx_count), GL_UNSIGNED_SHORT, NULL, 2);

	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(box.idx_count), GL_UNSIGNED_SHORT, nullptr);
}

void png::Renderer::DrawCircle(Vector2DType pos, Vector2DType scale, float r, float g, float b)
{
	glm::mat4 object_to_world{ 1.0f };

	{
		glm::mat4 translate{
			1.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 1.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			pos.getX(), pos.getY(), 0.0f, 1.0f
		};

		glm::mat4 scaling{
			scale.getX(), 0.0f, 0.0f, 0.0f,
			0.0f, scale.getY(), 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f
		};

		object_to_world = translate * scaling;
	}

	glm::mat4 object_to_hclip = view_to_hclip * object_to_world;

	glUseProgram(col_shader.id);
	glBindVertexArray(circle.vao);

	GLint loc{ glGetUniformLocation(col_shader.id, "_color") };
	if (loc >= 0)
	{
		float color[]{ r, g, b };
		glUniform3fv(loc, 1, color);
	}

	loc = glGetUniformLocation(col_shader.id, "_object_to_hclip");
	if (loc >= 0)
	{
		glUniformMatrix4fv(loc, 1, GL_FALSE, &object_to_hclip[0][0]);
	}

	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(circle.idx_count), GL_UNSIGNED_SHORT, nullptr);
}
