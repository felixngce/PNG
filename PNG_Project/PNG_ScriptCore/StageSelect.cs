using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class StageSelect : entityType
    {
        //0: Libra
        //1: Gemini
        entityType[] refEntity = null;

        bool transitToGame = false;
        bool onUILibra = false;
        bool onUIGemini = false;

        private positionComponentType libraBtn;
        private positionComponentType geminiBtn;

        private vector2DType libraTexSize;
        private vector2DType geminiTexSize;
        void onCreate()
        {
            transitToGame = false;

            //PlayCustomBGAnimation();
            getReferencedEntities(ref refEntity);

            libraBtn = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out libraTexSize);

            geminiBtn = refEntity[1].getComponent<positionComponentType>();
            refEntity[1].getTextureSize(out geminiTexSize);

            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(1.0);
        }

        void onUpdate(double dt)
        {
            #region Start Game
            if (transitToGame)
            {
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            #endregion
            #region UI
            inputType.getCurMousePos(out vector2DType mousePos);

            #region Libra Button
            if (Utility.isAonB(mousePos, libraBtn.pos, libraTexSize.x, libraTexSize.y))
            {
                if (!onUILibra)
                {
                    audioType.playSFX("UIHover");
                    onUILibra = true;
                }
                toggleHighlightLibraButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToGame = true;
                }
            }
            else
            {
                toggleHighlightLibraButton(false);
                onUILibra = false;
            }
            #endregion

            if (Utility.isAonB(mousePos, geminiBtn.pos, geminiTexSize.x, geminiTexSize.y))
            {
                if (!onUIGemini)
                {
                    audioType.playSFX("UIHover");
                    onUIGemini = true;
                }
                toggleHighlightGeminiButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToGame = true;

                }
            }
            else
            {
                toggleHighlightGeminiButton(false);
                onUIGemini = false;
            }
            #endregion
        }

        private async void PlayCustomBGAnimation()
        {
            for (int i = 1; i <= 6; i++)
            {
                SwitchBGTexture(i);
                await Task.Delay(100); // 0.1 seconds
            }

            for (int i = 6; i >= 1; i--)
            {
                SwitchBGTexture(i);
                await Task.Delay(100); // 0.1 seconds
            }

            // Recursive loop
            PlayCustomBGAnimation();
        }

        private void SwitchBGTexture(int texIndex)
        {
            textureComponentType tileTex = getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = $"Stage_Select_BG_{texIndex.ToString()}";
            tileTex.texture = newTex;
        }

        void toggleHighlightLibraButton(bool isHighlight)
        {
            textureComponentType tileTex = libraBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Stage_Button_Libra_Glow" : "Stage_Button_Libra";
            tileTex.texture = newTex;
        }

        void toggleHighlightGeminiButton(bool isHighlight)
        {
            textureComponentType tileTex = geminiBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Stage_Button_Gemini_Glow" : "Stage_Button_Gemini";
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
