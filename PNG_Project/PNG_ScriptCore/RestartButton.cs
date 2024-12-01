using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class restartButton : entityType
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

            if (inputType.isKeyPressed(keycodeType.kR) || isAonB(mousePos, btnPos.pos, texSize.x, texSize.y) && inputType.isMousePressed(0))
            {
                //sceneManager.loadScene("Game_Libra_01");
                //currentContext.getEditorContext().reloadScript = true;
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
