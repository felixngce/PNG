using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal class CutsceneController : entityType
    {
        entityType[] entities;
        entityType nextBtn;
        positionComponentType nextBtnPos;

        positionComponentType cutscenePos;
        vector2DType currentPos;

        bool isNextCutscene = false;
        int cutscenes = 3;
        int activeIndex = 0;
        private float targetX;
        private float xInterval = 1920f;
        private float slideSpeed = 640f; // Speed of sliding to the left

        void onCreate()
        {
            getReferencedEntities(ref entities);
            nextBtn = entities[0];
            nextBtnPos = nextBtn.getComponent<positionComponentType>();

            cutscenePos = getComponent<positionComponentType>();
            currentPos = cutscenePos.pos;
        }

        void onUpdate(double dt)
        {
            vector2DType cutscenePosVector = cutscenePos.pos;
            if (isNextCutscene && cutscenePosVector.x > targetX)
            {
                cutscenePosVector.x -= slideSpeed * (float)dt;
                cutscenePos.pos = cutscenePosVector;

                if (cutscenePosVector.x <= targetX)
                {
                    activeIndex++;
                    cutscenePosVector.x = targetX;
                    cutscenePos.pos = cutscenePosVector;
                    isNextCutscene = false;

                    if (activeIndex >= cutscenes)
                    {
                        Console.WriteLine("GOOO StageSelect");
                    }
                }
            }

            internalCall.getSceneMousePosition(out vector2DType mousePos);
            internalCall.getTextureSize(entityID, out vector2DType texSize);

            if (nextBtnPos == null) return;

            // Check if mouse on "next button"
            if (Utility.isAonB(mousePos, nextBtnPos.pos, texSize.x, texSize.y))
            {
                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    // Play SFX
                }

                if (inputType.isMousePressed(mouse.kMOUSE_BUTTON_LEFT))
                {
                    // next cutscene
                    Console.WriteLine("clicked");
                    targetX = currentPos.x + xInterval;
                    isNextCutscene = true;
                }
            }
        }
    }
}
