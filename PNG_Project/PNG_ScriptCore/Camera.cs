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
        static void getPosition(out float x, out float y)
        {
            internalCall.getCamPosition(out currentCameraPos.x, out currentCameraPos.y);
            x = currentCameraPos.x;
            y = currentCameraPos.y;
        }

        static void getPosition(out vector2DType camPos)
        {
            internalCall.getCamPosition(out currentCameraPos.x, out currentCameraPos.y);
            camPos = currentCameraPos;
        }

        static void setPosition(float x, float y)
        {
            currentCameraPos.x = x;
            currentCameraPos.y = y;
            internalCall.setCamPosition(currentCameraPos.x, currentCameraPos.y);
        }

        static void setPosition(vector2DType camPos)
        {
            currentCameraPos = camPos;
            internalCall.setCamPosition(currentCameraPos.x, currentCameraPos.y);
        }
    }
}
