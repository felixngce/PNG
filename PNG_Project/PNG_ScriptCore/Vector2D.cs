/* Start Header
*****************************************************************/
/*!
\file   Vector2D.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the vector 2D

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    [StructLayout(LayoutKind.Sequential)]
    public struct vector2DType
    {
        public float x;
        public float y;

        public vector2DType(float X, float Y) { this.x = X; this.y = Y; }


    }
}
