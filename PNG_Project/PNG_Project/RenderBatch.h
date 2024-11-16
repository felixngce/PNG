#pragma once

/*!************************************************************************
\file   RenderBatch.h
\author Peh Jun Wei Gabriel, peh.j, 2301454
\par    peh.j@digipen.edu
\date   04/11/2024

\brief
This file declares the batch rendering

**************************************************************************/


#include "GraphicsInclude.h"
#include <array>
#include "rendering.h"

namespace png {

	constexpr size_t MaxTextures = 32;
	constexpr size_t MaxQuadCount = 1000;
	constexpr size_t MaxVertexCount = MaxQuadCount * 4;
	constexpr size_t MaxIndexCount = MaxQuadCount * 6;

	struct Vertex {
		glm::vec3 Position;
		glm::vec4 Color;
		glm::vec2 TexCoords;
		float TexIndex;
	};

	struct RenderData {
		GLuint QuadVA = 0;
		GLuint QuadVB = 0;
		GLuint QUadIB = 0;

		GLuint WhiteTexture = 0;
		uint32_t WhiteTextureSlot = 0;

		uint32_t IndexCount = 0;

		Vertex* QuadBuffer = nullptr;
		Vertex* QuadBufferPtr = nullptr;

		std::array<uint32_t, MaxTextures> TextureSlots;
		uint32_t TextureSlotIndex = 1;

	};

	struct Stats {
		uint32_t DrawCount = 0;
		uint32_t QuadCount = 0;
	};



	class RenderBatch {
	public:
		// stats
		static RenderData s_Data;
		static Stats RenderStats;
		static GLuint ShaderProgam;
		static int* sampler2d;


		static void Init();
		static void Shutdown();

		static void BeginBatch();
		static void EndBatch();
		static void Flush();

		static void DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color, int tex_index);
		static void DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color, int tex_index,
							float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3);
		static void DrawString(const std::string& text, const glm::vec2& startPosition, const glm::vec2& size, const glm::vec4& color, int tex_index);

		static const Stats& GetStats();
		static void ResetStats();
	};
}
