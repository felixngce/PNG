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

		static void DrawSquare(Vec2 pos, f32 rot, Vec2 scale, Vec3 const &color);

		static void DrawSquare(Vec2 pos, f32 rot, Vec2 scale, AssetHandle tex);

		static void DrawCircle(Vec2 pos, Vec2 scale, Vec3 const &color);

		Renderer() = delete;
	};
}
