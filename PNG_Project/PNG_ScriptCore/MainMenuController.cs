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
        bool onUICredits = false;
        bool onUIStart = false;
        bool onUIQuit = false;

        private positionComponentType creditsBtn;
        private positionComponentType startBtn;
        private positionComponentType quitBtn;

        void onCreate()
        {
            exiting = false;

            getReferencedEntities(ref refEntity);

            creditsBtn = refEntity[0].getComponent<positionComponentType>();
            startBtn = refEntity[1].getComponent<positionComponentType>();
            quitBtn = refEntity[2].getComponent<positionComponentType>();

            Array.Resize(ref transEntity, refEntity.Count() - 3);
            transEntity[0] = refEntity[3];

            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(1.0);
        }

        void onUpdate(double dt)
        {
            #region Start Game
            if (exiting)
            {
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                sceneType.endSceneTransition("Game_Gemini-9", transitionFunction, transEntity, dt, 2.5);
            }
            #endregion

            #region UI
            inputType.getCurMousePos(out vector2DType mousePos);
            getTextureSize(out vector2DType textureSize);

            if (exiting) return;
            if (Utility.isAonB(mousePos, creditsBtn.pos, textureSize.x, textureSize.y))
            {
                //if (!onUICredits)
                //{
                //    audioType.playSFX("UIHover");
                //    onUICredits = true;
                //}
                //toggleHighlightCreditsButton(true);

                //if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                //{
                //    audioType.playSFX("UIHover");
                //    // Open credits
                //}
            }
            else
            {
                //toggleHighlightCreditsButton(false);
                //onUICredits = false;
            }

            if (Utility.isAonB(mousePos, startBtn.pos, textureSize.x, textureSize.y))
            {
                if (!onUIStart)
                {
                    audioType.playSFX("UIHover");
                    onUIStart = true;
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
                onUIStart = false;
            }

            if (Utility.isAonB(mousePos, quitBtn.pos, textureSize.x, textureSize.y))
            {
                if (!onUIQuit)
                {
                    audioType.playSFX("UIHover");
                    onUIQuit = true;
                }
                toggleHighlightQuitButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("QuitGame");
                    internalCall.quitGame();
                    // Exit Game
                }
            }
            else
            {
                toggleHighlightQuitButton(false);
                onUIQuit = false;
            }
            #endregion
        }

        void toggleHighlightCreditsButton(bool isHighlight)
        {
            textureComponentType tileTex = creditsBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Credits_New_Glow" : "Credits_New";
            tileTex.texture = newTex;
        }

        void toggleHighlightStartButton(bool isHighlight)
        {
            textureComponentType tileTex = startBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            //newTex.textureName = isHighlight ? "Play_Button_Glow_Small" : "Play_Button_Default_Small";
            newTex.textureName = isHighlight ? "Start_New_Glow" : "Start_New";
            tileTex.texture = newTex;
        }

        void toggleHighlightQuitButton(bool isHighlight)
        {
            textureComponentType tileTex = quitBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            //newTex.textureName = isHighlight ? "Quit_Button_Glow_Small" : "Quit_Button_Default_Small";
            newTex.textureName = isHighlight ? "Quit_New_Glow" : "Quit_New";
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
            if (accumulatedTime > transitionTime - 0.5)
            {
                audioType.stopBGM();
                accumulatedTime = transitionTime - 0.5;
            }
            audioType.setBGMVol(1.0 - accumulatedTime / (transitionTime - 0.5));
            #endregion
        }
    }
}
