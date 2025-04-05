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
using System.Threading;
using System.Threading.Tasks;

namespace png
{
    public class StageSelect : entityType
    {
        //0: Libra
        //1: Gemini
        entityType[] refEntity = null;
        entityType[] transEntity = null;

        bool transitToLibraLevelSelect = false;
        bool transitToGeminiLevelSelect = false;
        bool transitToMainMenu = false;
        bool transitToAquariusLevelSelect = false;
        bool onUILibra = false;
        bool onUIGemini = false;
        bool onUIBackBtn = false;
        bool onUIAquarius = false;

        private positionComponentType libraBtn;
        private positionComponentType geminiBtn;
        private positionComponentType aquariusBtn;
        private positionComponentType backBtn;
        private positionComponentType blackScreen;

        private vector2DType libraTexSize;
        private vector2DType geminiTexSize;
        private vector2DType aquariusTexSize;
        private vector2DType backBtnTexSize;
        private vector2DType blackScreenTexSize;

        private textComponentType stageCounterText;
        private textComponentType levelCompleteText;
        private textComponentType libraText;


        //private colorComponentType geminiUnlockedImgColor;
        private positionComponentType geminiUnlockedImg;
        private vector2DType geminiUnlockedImgTexSize;
        private colorComponentType girlCenterPiece;

        private bool showGeminiImage = false;
        private double geminiImageTimer = 0.0f;
        static private bool geminiCompletionImageShown = false;
        private double  geminiSlideTimer = 0.0f;
        float geminiSlideSpeed = 300.0f; // pixels per second
        float geminiSlideDuration = 1.0f; // Slide in over 1 second


        private bool entering = false;
        void onCreate()
        {
            transitToLibraLevelSelect = false;
            transitToGeminiLevelSelect = false;
            transitToAquariusLevelSelect = false;
            transitToMainMenu = false;



            //PlayCustomBGAnimation();
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            if (sceneType.getLastScene() == "Opening_Cutscene")
            {
                entering = true;
                color.a = 1;
            }
            else
            {
                color.a = 0;
            }
            colorClass.color = color;

            getReferencedEntities(ref refEntity);

            libraBtn = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out libraTexSize);

            geminiBtn = refEntity[1].getComponent<positionComponentType>();
            refEntity[1].getTextureSize(out geminiTexSize);

            backBtn = refEntity[2].getComponent<positionComponentType>();
            refEntity[2].getTextureSize(out backBtnTexSize);

            blackScreen = refEntity[3].getComponent<positionComponentType>();
            refEntity[3].getTextureSize(out blackScreenTexSize);

            Array.Resize(ref transEntity, refEntity.Count() - 3);
            transEntity[0] = refEntity[3];

            stageCounterText = refEntity[4].getComponent<textComponentType>();

            geminiUnlockedImg = refEntity[5].getComponent<positionComponentType>();
            refEntity[5].getTextureSize(out geminiUnlockedImgTexSize);

            levelCompleteText = refEntity[6].getComponent<textComponentType>();

            girlCenterPiece = refEntity[7].getComponent<colorComponentType>();

            libraText = refEntity[8].getComponent<textComponentType>();

            aquariusBtn = refEntity[9].getComponent<positionComponentType>();
            refEntity[9].getTextureSize(out aquariusTexSize);


            cameraType.setPosition(cameraType.defaultCameraPos);
            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(audioType.getBGMVol());
            hideNumberOfLevelsCompleted("Libra", 8);
            centrePieceVisible(true);

            
            
            
        }

        void onUpdate(double dt)
        {

            #region onEnter
            if (entering)
            {
                entering = !sceneType.enterSceneTransition(enterTransitionFunction, transEntity, dt, 1.5);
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
                sceneType.endSceneTransition("Stage_Select_Gemini_2", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToMainMenu)
            {
                sceneType.endSceneTransition("Main_Menu", transitionFunction, transEntity, dt, 0);
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToAquariusLevelSelect)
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
                    hoverForNumberOfLevelsCompleted("Libra", 8);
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
                if (onUILibra)
                {
                  hideNumberOfLevelsCompleted("Libra", 8);
                }
                toggleHighlightLibraButton(false);
                onUILibra = false;
            }
            #endregion

            #region Gemini Button
            if (Utility.isAonB(mousePos, geminiBtn.pos, geminiTexSize.x, geminiTexSize.y))
            {
                if (!ProgressionController.AreAllLevelsCompleted("Libra", 8))
                {
                    // Show locked state
                    toggleHighlightGeminiButton(false); // optional: use a locked visual
                    Console.WriteLine("Gemini is locked until Libra is completed.");
                    return;
                }

                if (!onUIGemini)
                {
                    audioType.playSFX("UIHover");
                    hoverForNumberOfLevelsCompleted("Gemini", 8);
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
                if (onUIGemini)
                {
                    hideNumberOfLevelsCompleted("Gemini", 12);
                }
                toggleHighlightGeminiButton(false);
                onUIGemini = false;
            }
            #endregion

            #region Aquarius Button
            if (Utility.isAonB(mousePos, aquariusBtn.pos, aquariusTexSize.x, aquariusTexSize.y))
            {
                if (!ProgressionController.AreAllLevelsCompleted("Gemini", 8))
                {
                    // Show locked state
                    toggleHighlightAquariusButton(false); // optional: use a locked visual
                    Console.WriteLine("Aquarius is locked until Libra is completed.");
                    return;
                }

                if (!onUIAquarius)
                {
                    audioType.playSFX("UIHover");
                    hoverForNumberOfLevelsCompleted("Aquarius", 8);
                    onUIAquarius = true;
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
                if (onUIAquarius)
                {
                    hideNumberOfLevelsCompleted("Aquarius", 12);
                }
                toggleHighlightAquariusButton(false);
                onUIAquarius = false;
            }
            #endregion

            inputType.mouseScroll(out double xoffSet, out double yOffset);
            if (xoffSet > 0)
            {
                Console.WriteLine("scroll up");
            }
            else if (xoffSet < 0)
            {
                Console.WriteLine("scroll down");
            }
            else
            {
                Console.WriteLine("no scroll");
            }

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
            if (!geminiCompletionImageShown && ProgressionController.AreAllLevelsCompleted("Libra", 8))
            {
                
                showGeminiImage = true;
                geminiImageTimer = 3.0f; // Show for 5 seconds
                geminiCompletionImageShown = true;

                geminiSlideTimer = 0.0f;
                Console.WriteLine("Libra completed! Slide in Gemini image.");
            }

            // Show image while timer is active
            if (showGeminiImage)
            {
                float targetX = 700.53f;

                /*
                colorType color = geminiUnlockedImgColor.color;
                color.a = 1.0f;
                geminiUnlockedImgColor.color = color;
                */
                // If image hasn't reached target position

                vector2DType currentPos = geminiUnlockedImg.pos;

                if (currentPos.x > targetX)
                {
                    currentPos.x -= geminiSlideSpeed * (float)dt;

                    // Clamp to avoid overshooting
                    if (currentPos.x < targetX)
                        currentPos.x = targetX;

                    geminiUnlockedImg.pos = currentPos;
                }


                else
                {
                    // Image is fully visible; start timer
                    geminiImageTimer -= dt;

                    if (geminiImageTimer <= 0.0)
                    {
                        // Hide the image
                        /*color.a = 0.0f;
                        geminiUnlockedImgColor.color = color;
                        */
                        // Hide the image by moving it back off screen
                        currentPos.x = 1180.53f;
                        geminiUnlockedImg.pos = currentPos;

                        showGeminiImage = false;

                        Console.WriteLine("Hiding image after 5 seconds.");
                    }
                }
            }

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

            if (!ProgressionController.AreAllLevelsCompleted("Libra", 8))
            {
                newTex.textureName = "Stage_Button_Locked";
            }
            else { 
                newTex.textureName = isHighlight ? "Stage_Button_Gemini_Glow" : "Stage_Button_Gemini";
            }
            tileTex.texture = newTex;
        }

        void toggleHighlightAquariusButton(bool isHighlight)
        {
            textureComponentType tileTex = geminiBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (!ProgressionController.AreAllLevelsCompleted("Libra", 8))
            {
                newTex.textureName = "Stage_Button_Locked";
            }
            else
            {
                newTex.textureName = isHighlight ? "Stage_Button_Gemini_Glow" : "Stage_Button_Gemini";
            }
            tileTex.texture = newTex;
        }

        void toggleHighlightBackButton(bool isHighlight)
        {
            textureComponentType tileTex = backBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "BackSelected_Glow" : "BackSelected";
            tileTex.texture = newTex;
        }

        void hoverForNumberOfLevelsCompleted(string stage, int levelsCount)
        {
            centrePieceVisible(false);
            Console.WriteLine($"{ProgressionController.GetCompletedLevelCount(stage, levelsCount)}/8 Level Unlocked");

            int unlockedLevels = ProgressionController.GetCompletedLevelCount(stage, levelsCount);
            // int totalStages = 8;
  
            string formattedLevel = unlockedLevels.ToString("D2");

            string formattedLevelsCount = levelsCount.ToString("D2");

            textType newText = stageCounterText.text;
            newText.textName = $"{formattedLevel}/{formattedLevelsCount}";
            stageCounterText.text = newText;

            textType newText2 = levelCompleteText.text;
            newText2.textName = "Levels Completed:";
            levelCompleteText.text = newText2;

            textType newText3 = libraText.text;
            newText3.textName = stage;
            libraText.text = newText3;

        }

        private void centrePieceVisible(bool value)
        {
            colorComponentType colorClass = girlCenterPiece;
            colorType color = colorClass.color;
            color.a = value ? 1 : 0;
            colorClass.color = color;
            Console.WriteLine("i am pop up");
        }

        void hideNumberOfLevelsCompleted(string stage, int levelsCount)
        {
            centrePieceVisible(true);
            textType newText = stageCounterText.text;
            newText.textName = "";
            stageCounterText.text = newText;
            textType newText2 = levelCompleteText.text;
            newText2.textName = "";
            levelCompleteText.text = newText2;
           textType newText3 = libraText.text;
            newText3.textName = "";
            libraText.text = newText3;
        }

        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
           
        }

        void enterTransitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region Visual Transition
            if (accumulatedTime > 0.2)
            {
                colorComponentType colorClass = getComponent<colorComponentType>();
                colorType color = colorClass.color;
                color.a = 1.0f - (float)(accumulatedTime / transitionTime);
                colorClass.color = color;
            }
            
            #endregion

            #region Audio Transition
            audioType.setBGMVolAtTransition(audioType.getBGMVol() * (accumulatedTime / transitionTime));
            #endregion
        }

    }
}
