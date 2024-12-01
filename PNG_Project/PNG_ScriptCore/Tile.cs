using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class tile : entityType
    {
        protected positionComponentType tilePos;

        protected virtual void onCreate()
        {
            tilePos = getComponent<positionComponentType>();
        }

        protected virtual void onUpdate(double dt)
        {
            internalCall.getSceneMousePosition(out vector2DType mousePos);
            internalCall.getTextureSize(entityID, out vector2DType texSize);
            
            // Check if mouse on tile
            if (isAonB(mousePos, tilePos.pos, texSize.x, texSize.y) && inputType.isMousePressed(0))
            {
                tilePos.pos = mousePos;
            }
            //// Check if tile on any grid
            //else if (inputType.isMouseReleased(0))
            //{
            //    boardGrid[] grids = boardController.instance.GetAllGrids();
            //    for (int i = 0; i < grids.Count(); i++)
            //    {
            //        if (isAonB(tilePos.pos, grids[i].getGridPos(), texSize.x, texSize.y))
            //        {
            //            tilePos.pos = grids[i].getGridPos();
            //            break;
            //        }
            //    }
            //}
        }

        protected bool isAonB(vector2DType aPos, vector2DType bPos, float gridWidth, float gridHeight)
        {
            float halfGridWidth = gridWidth / 2;
            float halfGridHeight = gridHeight / 2;
            if (bPos.x > aPos.x - halfGridWidth &&
                bPos.x < aPos.x + halfGridWidth &&
                bPos.y > aPos.y - halfGridHeight &&
                bPos.y < aPos.y + halfGridHeight)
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