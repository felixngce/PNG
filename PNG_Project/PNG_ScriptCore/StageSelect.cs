/* Start Header
*****************************************************************/
/*!
\file   StageSelect.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447
        Sherrayne Chloe Tay, tay.h, 2301525

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu
        tay.h@digipen.edu

\date Mar 10, 2025
\brief this is cs for the stage select

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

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
        //2: Aquarius
        entityType[] refEntity = null;
        entityType[] transEntity = null;

        bool transitToLibraLevelSelect = false;
        bool transitToGeminiLevelSelect = false;
        bool transitToAquariusLevelSelect = false;
        bool transitToMainMenu = false;
        bool onUILibra = false;
        bool onUIGemini = false;
        bool onUIAqua = false;
        bool onUIBackBtn = false;

        private positionComponentType libraBtn;
        private positionComponentType geminiBtn;
        private positionComponentType aquaBtn;
        private positionComponentType backBtn;
        private positionComponentType blackScreen;

        private vector2DType libraTexSize;
        private vector2DType geminiTexSize;
        private vector2DType aquaTexSize;
        private vector2DType backBtnTexSize;
        private vector2DType blackScreenTexSize;

        private bool entering = false;
        void onCreate()
        {
            transitToLibraLevelSelect = false;
            transitToGeminiLevelSelect = false;
            transitToAquariusLevelSelect = false;
            transitToMainMenu = false;

            if (sceneType.getLastScene() == "Opening_Cutscene")
            {
                entering = true;
                colorComponentType colorClass = getComponent<colorComponentType>();
                colorType color = colorClass.color;
                color.a = 1;
                colorClass.color = color;
            }

            getReferencedEntities(ref refEntity);

            libraBtn = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out libraTexSize);

            geminiBtn = refEntity[1].getComponent<positionComponentType>();
            refEntity[1].getTextureSize(out geminiTexSize);

            backBtn = refEntity[2].getComponent<positionComponentType>();
            refEntity[2].getTextureSize(out backBtnTexSize);

            blackScreen = refEntity[3].getComponent<positionComponentType>();
            refEntity[3].getTextureSize(out blackScreenTexSize);

            aquaBtn = refEntity[4].getComponent<positionComponentType>();
            refEntity[4].getTextureSize(out aquaTexSize);

            Array.Resize(ref transEntity, refEntity.Count() - 3);
            transEntity[0] = refEntity[3];

            cameraType.setPosition(cameraType.defaultCameraPos);
            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(audioType.getBGMVol());
        }

        void onUpdate(double dt)
        {
            #region onEnter
            if (entering)
            {
                entering = !sceneType.enterSceneTransition(enterTransitionFunction, transEntity, dt, 1.0);
            }
            #endregion
            #region Start Game
            if (transitToLibraLevelSelect)
            {
                sceneType.endSceneTransition("Stage_Select_Libra", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToGeminiLevelSelect)
            {
                sceneType.endSceneTransition("Stage_Select_Gemini", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToAquariusLevelSelect)
            {
                sceneType.endSceneTransition("Stage_Select_Aquarius", transitionFunction, transEntity, dt, 0);
                return;
            }
            if (transitToMainMenu)
            {
                sceneType.endSceneTransition("Main_Menu", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            #endregion
            #region UI
            inputType.getCurMousePos(out vector2DType mousePos);

            #region Libra Button
            if (Utility.isAonB(mousePos, libraBtn.pos, libraTexSize.x, libraTexSize.y))
            {
                Console.WriteLine("hello");
                if (!onUILibra)
                {
                    audioType.playSFX("UIHover");
                    onUILibra = true;
                }
                toggleHighlightLibraButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLibraLevelSelect = true;
                }
            }
            else
            {
                toggleHighlightLibraButton(false);
                onUILibra = false;
            }
            #endregion

            #region Gemini Button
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
                   transitToGeminiLevelSelect = true;

                }
            }
            else
            {
                toggleHighlightGeminiButton(false);
                onUIGemini = false;
            }
            #endregion

            #region Aquarius Button
            if (Utility.isAonB(mousePos, aquaBtn.pos, aquaTexSize.x, aquaTexSize.y))
            {
                if (!onUIAqua)
                {
                    audioType.playSFX("UIHover");
                    onUIAqua = true;
                }
                toggleHighlightAquariusButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToAquariusLevelSelect = true;

                }
            }
            else
            {
                toggleHighlightAquariusButton(false);
                onUIAqua = false;
            }
            #endregion

            #region Back Button
            if (Utility.isAonB(mousePos, backBtn.pos, backBtnTexSize.x, backBtnTexSize.y))
            {
                if (!onUIBackBtn)
                {
                    audioType.playSFX("UIHover");
                    onUIBackBtn = true;
                }
                toggleHighlightBackButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToMainMenu = true;

                }
            }
            else
            {
                toggleHighlightBackButton(false);
                onUIBackBtn = false;
            }
            #endregion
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
        void toggleHighlightAquariusButton(bool isHighlight)
        {
            textureComponentType tileTex = aquaBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Stage_Button_Aquarius_Glow" : "Stage_Button_Aquarius";
            tileTex.texture = newTex;
        }

        void toggleHighlightBackButton(bool isHighlight)
        {
            textureComponentType tileTex = backBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "BackSelected_Glow" : "BackSelected";
            tileTex.texture = newTex;
        }

        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
           
        }

        void enterTransitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region Visual Transition
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 1.0f - (float)(accumulatedTime / transitionTime);
            colorClass.color = color;
            #endregion

            #region Audio Transition
            audioType.setBGMVolAtTransition(audioType.getBGMVol() * (accumulatedTime / transitionTime));
            #endregion
        }
    }
}
