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
        bool onUI = false;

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
                if (!onUI)
                {
                    audioType.playSFX("UIHover");
                    onUI = true;
                }
                toggleHighlightStartButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    exiting = true;
                }
            }
            else
            {
                toggleHighlightStartButton(false);
                onUI = false;
            }

            if (Utility.isAonB(mousePos, quitBtn.pos, textureSize.x, textureSize.y))
            {
                if (!onUI)
                {
                    audioType.playSFX("UIHover");
                    onUI = true;
                }
                toggleHighlightQuitButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("QuitGame");
                    // Exit Game
                }
            }
            else
            {
                toggleHighlightQuitButton(false);
                //onUI = false;
            }
            #endregion

            #region Start Game
            if (exiting)
            {
                sceneType.endSceneTransition("Game_Libra_01", transitionFunction, transEntity, dt, 2.5);
            }
            #endregion
        }

        void toggleHighlightStartButton(bool isHighlight)
        {
            textureComponentType tileTex = startBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Play_Button_Glow_Small" : "Play_Button_Default_Small";
            tileTex.texture = newTex;
        }

        void toggleHighlightQuitButton(bool isHighlight)
        {
            textureComponentType tileTex = quitBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Quit_Button_Glow_Small" : "Quit_Button_Default_Small";
            tileTex.texture = newTex;
        }

        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region Visual Transition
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
