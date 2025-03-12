using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal class CutsceneController : entityType
    {
        entityType[] cutscenes;
        positionComponentType cutscenePos;
        int activeIndex = 0;

        void onCreate()
        {
            getReferencedEntities(ref cutscenes);
            DisplayCutscene(activeIndex);
        }

        void onUpdate(double dt)
        {
            internalCall.getSceneMousePosition(out vector2DType mousePos);
            internalCall.getTextureSize(entityID, out vector2DType texSize);

            if (cutscenePos == null) return;

            // Check if mouse on current cutscene
            if (Utility.isAonB(mousePos, cutscenePos.pos, texSize.x, texSize.y))
            {
                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    // Play SFX
                }

                if (inputType.isMousePressed(mouse.kMOUSE_BUTTON_LEFT))
                {
                    
                }             
            }
        }

        private void DisplayCutscene(int displayIndex)
        {
            if (cutscenes.Count() > 0)
            {
                cutscenePos = cutscenes[activeIndex].getComponent<positionComponentType>();

                for (int i = 0; i < cutscenes.Count(); i++)
                {
                    // Only show the cutscene texture passed by the displayIndex
                    colorComponentType cutsceneColorClass = cutscenes[i].getComponent<colorComponentType>();
                    colorType color = cutsceneColorClass.color;
                    color.a = i == displayIndex ? 1 : 0;
                    cutsceneColorClass.color = color;
                }
            }
        }
    }
}
