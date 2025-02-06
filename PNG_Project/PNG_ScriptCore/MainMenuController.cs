using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal class MainMenuController : entityType
    {
        entityType[] refEntity = null;

        entityType[] transEntity = null;
        bool exiting = false;

        private positionComponentType startBtn;
        private positionComponentType quitBtn;

        void onCreate()
        {
            exiting = false;

            getReferencedEntities(ref refEntity);

            startBtn = refEntity[0].getComponent<positionComponentType>();
            quitBtn = refEntity[1].getComponent<positionComponentType>();

            Array.Resize(ref transEntity, refEntity.Count() - 2);
            transEntity[0] = refEntity[2];

            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(1.0);
        }

        void onUpdate(double dt)
        {
            #region UI
            inputType.getCurMousePos(out vector2DType mousePos);
            getTextureSize(out vector2DType textureSize);
            if (Utility.isAonB(mousePos, startBtn.pos, textureSize.x, textureSize.y))
            {
                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("UIClick");
                    exiting = true;
                }
            }
            else if (Utility.isAonB(mousePos, quitBtn.pos, textureSize.x, textureSize.y))
            {
                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("UIClick");
                    // Exit Game
                }
            }
            #endregion

            #region Start Game
            if (exiting)
            {
                sceneType.endSceneTransition("Game_Libra_01", transitionFunction, transEntity, dt, 1.0);
            }
            #endregion

        }

        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region visual Transition
            colorComponentType colorClass = entities[0].getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = (float)(accumulatedTime / transitionTime);
            colorClass.color = color;
            #endregion

            #region Audio Transition
            audioType.setBGMVol(1.0 - accumulatedTime / transitionTime);
            #endregion
        }
    }
}
