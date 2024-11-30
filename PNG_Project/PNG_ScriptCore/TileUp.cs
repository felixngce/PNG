using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class tileUp : entityType
    {
        protected positionComponentType tilePos;

        void onCreate()
        {
            tilePos = getComponent<positionComponentType>();
        }

        void onUpdate(double dt)
        {
            //if (isMouseOnTile() && inputType.isMousePressed(0))
            //{
            //    tilePos.pos = internalCall.getSceneMousePosition();
            //}
            vector2DType mousePos;

            internalCall.getSceneMousePosition(out mousePos);
            if (inputType.isMousePressed(0))
            {
                tilePos.pos = mousePos;
            }
        }

        bool isMouseOnTile(vector2DType mousePos, vector2DType tilePos, float gridWidth, float gridHeight)
        {
            float halfGridWidth = gridWidth / 2;
            float halfGridHeight = gridHeight / 2;
            if (tilePos.x > mousePos.x - halfGridWidth &&
                tilePos.x < mousePos.x + halfGridWidth &&
                tilePos.y > mousePos.y - halfGridHeight &&
                tilePos.y < mousePos.y + halfGridHeight)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
    }
}
