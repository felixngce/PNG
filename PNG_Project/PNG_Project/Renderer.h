// TODO(Dedrick): This functions are not final and are purely for quick visualization.

#pragma once

#include "Sheeeep/Types.h"
#include "Sheeeep/AssetDatabase/AssetHandle.h"
#include "Sheeeep/Math/Matrix4x4.h"
#include "Sheeeep/Math/Vector2.h"
#include "Sheeeep/Math/Vector3.h"

namespace SE
{
	struct Renderer
	{
		static void Init();

		static void Shutdown();

		static void SetProjectionMatrix(Mat4 const &m);

		static void SetClearColor(f32 r, f32 g, f32 b);

		static void ClearColorBuffer();

		static void DrawSquare(Vector2DType pos, f32 rot, Vector2DType scale, Vec3 const &color);

		static void DrawSquare(Vector2DType pos, f32 rot, Vector2DType scale, AssetHandle tex);

		static void DrawCircle(Vector2DType pos, Vector2DType scale, Vec3 const &color);

		Renderer() = delete;
	};
}
