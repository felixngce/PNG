using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal class SceneController : entityType
    {
        //protected positionComponentType entityPos;

        void onCreate()
        {
            //audioType.playBGM("MainBGM");
            //entityPos = getComponent<positionComponentType>();
        }

        void onUpdate(double dt)
        {
            //internalCall.getSceneMousePosition(out vector2DType mousePos);
            //internalCall.getTextureSize(entityID, out vector2DType texSize);
            //if (isAonB(mousePos, entityPos.pos, texSize.x, texSize.y))
            //{
            //    if(inputType.isMousePressed(0))
            //    {
            //        audioType.playSFX("UIClick");
            //        sceneType.loadScene("Game_Libra_01", 1.0);
            //    }
            //    else if(inputType.isMouseReleased(0))
            //    {
            //        return;
            //    }
            //}        
        }

        //protected bool isAonB(vector2DType aPos, vector2DType bPos, float gridWidth, float gridHeight)
        //{
        //    float halfGridWidth = gridWidth / 2;
        //    float halfGridHeight = gridHeight / 2;
        //    if (bPos.x > aPos.x - halfGridWidth &&
        //        bPos.x < aPos.x + halfGridWidth &&
        //        bPos.y > aPos.y - halfGridHeight &&
        //        bPos.y < aPos.y + halfGridHeight)
        //    {
        //        return true;
        //    }
        //    else
        //    {
        //        return false;
        //    }
        //}

    }
}
