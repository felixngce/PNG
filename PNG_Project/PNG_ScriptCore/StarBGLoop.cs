using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class StartBGLoop : entityType
    {
        protected positionComponentType bgPos;
        protected vector2DType startPos;

        //private float startX = 1390f;
        private float endX = -2330f;
        private float slideSpeed = 120f; // Speed of sliding to the left

        protected virtual void onCreate()
        {
            bgPos = getComponent<positionComponentType>();
            startPos = bgPos.pos;
        }

        protected virtual void onUpdate(double dt)
        {
            vector2DType bgPosVector = bgPos.pos;

            // Slide slowly to the left
            if (bgPosVector.x > endX)
            {
                bgPosVector.x -= slideSpeed * (float)dt;
                bgPos.pos = bgPosVector;
            }
            else
            {
                // Reloop pos
                bgPos.pos = startPos;
            }
        }
    }
}
