
#pragma once

////////////////////////
/*
this file is just for physics to draw 
shape. will omit after
*/
///////////////////////

#include "Matrix3x3.h"
#include "Vector2D.h"

namespace png
{
	struct Renderer
	{
		static void Init();

		static void Shutdown();

		static void SetClearColor(float r, float g, float b);

		static void ClearColorBuffer();

		static void DrawSquare(Vector2DType pos, float rot, Vector2DType scale, float r, float g, float b);

		static void DrawCircle(Vector2DType pos, Vector2DType scale, float r, float g, float b);

		Renderer() = delete;
	};
}
