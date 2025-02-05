/* Start Header
*****************************************************************/
/*!
\file RenderBatch.h
\author Peh Jun Wei Gabriel, 2301454, peh.j
\date November 8, 2024
\par peh.j@digipen.edu

\brief This file contains the declarations for the RenderBatch class, which
	   manages rendering batches, including quads and strings, and the associated
	   OpenGL data and states.

The RenderBatch class provides functions to initialize and shut down
the rendering batch system, start and end batches, and draw quads and text strings.
It also maintains rendering statistics for performance analysis.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
*/
/* End Header
*****************************************************************/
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


		std::array<uint32_t, MaxTextures> TextureSlots = {};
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
		static void DrawStrings(const std::vector<std::string>& text, const std::vector<glm::vec2>& position, const std::vector<glm::vec2>& size, const std::vector<glm::vec4>& color, std::vector< int >tex_index);

	};
}
