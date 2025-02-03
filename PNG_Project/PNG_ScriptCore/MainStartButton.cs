using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal class MainStartButton : entityType
    {
        protected positionComponentType btnPos;

        void onCreate()
        {
            btnPos = getComponent<positionComponentType>();
        }

        void onUpdate(double dt)
        {
            internalCall.getSceneMousePosition(out vector2DType mousePos);
            internalCall.getTextureSize(entityID, out vector2DType texSize);
            if (isAonB(mousePos, btnPos.pos, texSize.x, texSize.y))
            {
                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("UIClick");
                    sceneType.loadScene("Game_Libra_01", 1.0);
                }
            }
        }

        bool isAonB(vector2DType aPos, vector2DType bPos, float gridWidth, float gridHeight)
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
