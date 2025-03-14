/* Start Header
*****************************************************************/
/*!
\file   Camera.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu

\date   Mar 10, 2025
\brief  this is cs for camera

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal static class cameraType
    {
        static private vector2DType currentCameraPos;
        static public void getPosition(out float x, out float y)
        {
            internalCall.getCamPosition(out currentCameraPos.x, out currentCameraPos.y);
            x = currentCameraPos.x;
            y = currentCameraPos.y;
        }

        static public void getPosition(out vector2DType camPos)
        {
            internalCall.getCamPosition(out currentCameraPos.x, out currentCameraPos.y);
            camPos = currentCameraPos;
        }

        static public void setPosition(float x, float y)
        {
            currentCameraPos.x = x;
            currentCameraPos.y = y;
            internalCall.setCamPosition(currentCameraPos.x, currentCameraPos.y);
        }

        static public void setPosition(vector2DType camPos)
        {
            currentCameraPos = camPos;
            internalCall.setCamPosition(currentCameraPos.x, currentCameraPos.y);
        }

        public static vector2DType defaultCameraPos = new vector2DType(0.0f, 0.0f);
    }
}
