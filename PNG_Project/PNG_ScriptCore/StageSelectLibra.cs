/* Start Header
*****************************************************************/
/*!
\file   StageSelectLibra.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447
        Sherrayne Chloe Tay, tay.h, 2301525

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu
        tay.h@digipen.edu

\date Mar 10, 2025
\brief this is cs for the stage select for libra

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
using System.Reflection.Emit;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class StageSelectLibra : entityType
    {
        private readonly vector2DType defaultCamPosition = new vector2DType(0, -1300);

        //0: Level 1
        //1: Level 2
        //2: Level 3
        //3: Level 4.1
        //4: Level 4.2
        //5: Level 5
        //6: Level 6
        //7: Level 7

        //8: Number 1
        //9: Number 2
        //10: Number 3
        //11: Number 4
        //12: Number 5
        //13: Number 6
        //14: Number 7
        //15: Number 8

        entityType[] refEntity = null;
        entityType[] transEntity = null;

        bool transitToLevel_1 = false;
        bool onUILevel_1 = false;

        bool transitToLevel_2 = false;
        bool onUILevel_2 = false;

        bool transitToLevel_3 = false;
        bool onUILevel_3 = false;

        bool transitToLevel_41 = false;
        bool onUILevel_41 = false;

        bool transitToLevel_42 = false;
        bool onUILevel_42 = false;

        bool transitToLevel_5 = false;
        bool onUILevel_5 = false;

        bool transitToLevel_6 = false;
        bool onUILevel_6 = false;

        bool transitToLevel_7 = false;
        bool onUILevel_7 = false;

        bool transitToLevel_back = false;
        bool onUILevel_back = false;



        private positionComponentType Level_1_Btn;
        private positionComponentType Level_2_Btn;
        private positionComponentType Level_3_Btn;
        private positionComponentType Level_41_Btn;
        private positionComponentType Level_42_Btn;
        private positionComponentType Level_5_Btn;
        private positionComponentType Level_6_Btn;
        private positionComponentType Level_7_Btn;
        private positionComponentType back_Btn;
        private positionComponentType LevelLockPopUp;
        private positionComponentType blackScreen;
        private positionComponentType progressBar_1;
        private positionComponentType progressBar_2;
        private positionComponentType progressBar_31;
        private positionComponentType progressBar_32;
        private positionComponentType progressBar_4;
        private positionComponentType progressBar_51;
        private positionComponentType progressBar_52;
        private positionComponentType progressBar_6;
        private positionComponentType progressBar_7;
        private textureComponentType geminiBtn;
        private textureComponentType aquariusBtn;

        private vector2DType TexSize_1;
        private vector2DType TexSize_2;
        private vector2DType TexSize_3;
        private vector2DType TexSize_41;
        private vector2DType TexSize_42;
        private vector2DType TexSize_5;
        private vector2DType TexSize_6;
        private vector2DType TexSize_7;
        private vector2DType TexSize_backBtn;
        private vector2DType LevelLockPopUpTexSize;
        private vector2DType blackScreenTexSize;
        private vector2DType progressBarTexSize_1;
        private vector2DType progressBarTexSize_2;
        private vector2DType progressBarTexSize_31;
        private vector2DType progressBarTexSize_32;
        private vector2DType progressBarTexSize_4;
        private vector2DType progressBarTexSize_51;
        private vector2DType progressBarTexSize_52;
        private vector2DType progressBarTexSize_6;
        private vector2DType progressBarTexSize_7;

        private bool camTransit = true;

        void onCreate()
        {
            camTransit = true;

            transitToLevel_1 = false;
            transitToLevel_2 = false;
            transitToLevel_3 = false;
            transitToLevel_41 = false;
            transitToLevel_42 = false;
            transitToLevel_5 = false;
            transitToLevel_6 = false;
            transitToLevel_7 = false;
            transitToLevel_back = false;

            getReferencedEntities(ref refEntity);

            Level_1_Btn = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out TexSize_1);

            Level_2_Btn = refEntity[1].getComponent<positionComponentType>();
            refEntity[1].getTextureSize(out TexSize_2);

            Level_3_Btn = refEntity[2].getComponent<positionComponentType>();
            refEntity[2].getTextureSize(out TexSize_3);

            Level_41_Btn = refEntity[3].getComponent<positionComponentType>();
            refEntity[3].getTextureSize(out TexSize_41);

            Level_42_Btn = refEntity[4].getComponent<positionComponentType>();
            refEntity[4].getTextureSize(out TexSize_42);

            Level_5_Btn = refEntity[5].getComponent<positionComponentType>();
            refEntity[5].getTextureSize(out TexSize_5);

            Level_6_Btn = refEntity[6].getComponent<positionComponentType>();
            refEntity[6].getTextureSize(out TexSize_6);

            Level_7_Btn = refEntity[7].getComponent<positionComponentType>();
            refEntity[7].getTextureSize(out TexSize_7);

            back_Btn = refEntity[8].getComponent<positionComponentType>();
            refEntity[8].getTextureSize(out TexSize_backBtn);

            LevelLockPopUp = refEntity[9].getComponent<positionComponentType>();
            refEntity[9].getTextureSize(out LevelLockPopUpTexSize);

            blackScreen = refEntity[10].getComponent<positionComponentType>();
            refEntity[10].getTextureSize(out blackScreenTexSize);

            Array.Resize(ref transEntity, refEntity.Count() - 10);
            transEntity[0] = refEntity[10];

            InitializeNumbers();

            progressBar_1 = refEntity[19].getComponent<positionComponentType>();
            refEntity[19].getTextureSize(out progressBarTexSize_1);

            progressBar_2 = refEntity[20].getComponent<positionComponentType>();
            refEntity[20].getTextureSize(out progressBarTexSize_2);

            progressBar_31 = refEntity[21].getComponent<positionComponentType>();
            refEntity[21].getTextureSize(out progressBarTexSize_31);

            progressBar_32 = refEntity[22].getComponent<positionComponentType>();
            refEntity[22].getTextureSize(out progressBarTexSize_32);

            progressBar_4 = refEntity[23].getComponent<positionComponentType>();
            refEntity[23].getTextureSize(out progressBarTexSize_4);

            progressBar_51 = refEntity[24].getComponent<positionComponentType>();
            refEntity[24].getTextureSize(out progressBarTexSize_51);

            progressBar_52 = refEntity[25].getComponent<positionComponentType>();
            refEntity[25].getTextureSize(out progressBarTexSize_52);

            progressBar_6 = refEntity[26].getComponent<positionComponentType>();
            refEntity[26].getTextureSize(out progressBarTexSize_6);

            progressBar_7 = refEntity[27].getComponent<positionComponentType>();
            refEntity[27].getTextureSize(out progressBarTexSize_7);

            geminiBtn = refEntity[28].getComponent<textureComponentType>();

            aquariusBtn = refEntity[29].getComponent<textureComponentType>();



            MakePopUpInvisible();

            InitializeButtons();
            UpdateLevelTextures("Libra"); // Example stage
            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(audioType.getBGMVol());
            ProgressBarUpdate();
            HighlightGeminiButton();
            HighlightAquariusButton();


        }

        void onUpdate(double dt)
        {
            
            #region Start Game
            if (transitToLevel_1)
            {

                sceneType.endSceneTransition("Game_Tutorial-1", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_2)
            {

                sceneType.endSceneTransition("Game_Libra-2", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_3)
            {

                sceneType.endSceneTransition("Game_Libra-3", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_41)
            {

                sceneType.endSceneTransition("Game_Libra-4", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_42)
            {

                sceneType.endSceneTransition("Game_Libra-5", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_5)
            {

                sceneType.endSceneTransition("Game_Libra-6", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_6)
            {

                sceneType.endSceneTransition("Game_Libra-7", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_7)
            {

                sceneType.endSceneTransition("Game_Libra-8", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_back)
            {

                sceneType.endSceneTransition("Stage_Select", backTransitionFunction, transEntity, dt, 2);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            #endregion

            #region Camera Movement
            if (camTransit)
            {
                //Camera movement only happen if coming from stage select scene
                double transTime = sceneType.getLastScene() == "Stage_Select" ? 2 : 0;
                camTransit = !sceneType.enterSceneTransition(enterTransitionFunction, transEntity, dt, transTime);
            }
            #endregion

            #region UI
            //Cant use UI if cam transitioning 
            if (camTransit) return;

            inputType.getCurMousePos(out vector2DType mousePos);
            //mousePos.y -= 1030f;
            #region Level 1 Button
            if (Utility.isAonB(mousePos, Level_1_Btn.pos.position, TexSize_1.x, TexSize_1.y))
            {
                //mousePos.y -= 1030.0f;
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 1 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Libra", 1);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_1_Btn);
                    //audioType.playSFX("UIHover");
                    MakePopUpVisible();
                    onUILevel_1 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");
                        //MakePopUpVisible(0);
                        transitToLevel_1 = false;
                    }

                    return;
                }
                if (!onUILevel_1)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_1 = true;
                }
                toggleHighlightLevelButton(true, Level_1_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_1 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_1_Btn);
                MakePopUpInvisible();
                onUILevel_1 = false;
            }
            #endregion

            #region Level 2 Button
            if (Utility.isAonB(mousePos, Level_2_Btn.pos.position, TexSize_2.x, TexSize_2.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 2 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Libra", 2);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_2_Btn);
                    //audioType.playSFX("UIHover");
                    MakePopUpVisible();
                    onUILevel_2 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");
                        //MakePopUpVisible(1);
                        transitToLevel_2 = false;
                    }

                    return;
                }
                if (!onUILevel_2 && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("UIHover");
                    onUILevel_2 = true;
                }
                toggleHighlightLevelButton(true, Level_2_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT) && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_2 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_2_Btn);
                MakePopUpInvisible();
                onUILevel_2 = false;
            }
            #endregion

            #region Level 3 Button
            if (Utility.isAonB(mousePos, Level_3_Btn.pos.position, TexSize_3.x, TexSize_3.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 3 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Libra", 3);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_3_Btn);
                    //audioType.playSFX("UIHover");
                    MakePopUpVisible();
                    onUILevel_3 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");
                        //MakePopUpVisible(2);
                        transitToLevel_3 = false;
                    }

                    return;
                }
                if (!onUILevel_3 && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("UIHover");
                    onUILevel_3 = true;
                }
                toggleHighlightLevelButton(true, Level_3_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT) && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_3 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_3_Btn);
                MakePopUpInvisible();
                onUILevel_3 = false;
            }
            #endregion

            #region Level 41 Button
            if (Utility.isAonB(mousePos, Level_41_Btn.pos.position, TexSize_41.x, TexSize_41.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 4 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Libra", 4);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_41_Btn);
                    //audioType.playSFX("UIHover");
                    MakePopUpVisible();
                    onUILevel_41 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");
                        //MakePopUpVisible(3);
                        transitToLevel_41 = false;
                    }

                    return;
                }
                if (!onUILevel_41 && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("UIHover");
                    onUILevel_41 = true;
                }
                toggleHighlightLevelButton(true, Level_41_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT) && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_41 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_41_Btn);
                MakePopUpInvisible();
                onUILevel_41 = false;
            }
            #endregion

            #region Level 42 Button
            if (Utility.isAonB(mousePos, Level_42_Btn.pos.position, TexSize_42.x, TexSize_42.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 5 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Libra", 5);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_42_Btn);
                    //audioType.playSFX("UIHover");
                    MakePopUpVisible();
                    onUILevel_42 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");
                        //MakePopUpVisible(4);
                        transitToLevel_42 = false;
                    }

                    return;
                }
                if (!onUILevel_42 && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("UIHover");
                    onUILevel_42 = true;
                }
                toggleHighlightLevelButton(true, Level_42_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT) && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_42 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_42_Btn);
                MakePopUpInvisible();
                onUILevel_42 = false;
            }
            #endregion

            #region Level 5 Button
            if (Utility.isAonB(mousePos, Level_5_Btn.pos.position, TexSize_5.x, TexSize_5.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 6 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Libra", 6);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_5_Btn);
                    //audioType.playSFX("UIHover");
                    MakePopUpVisible();
                    onUILevel_5 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");
                        //MakePopUpVisible(5);
                        transitToLevel_5 = false;
                    }

                    return;
                }
                if (!onUILevel_5 && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("UIHover");
                    onUILevel_5 = true;
                }
                toggleHighlightLevelButton(true, Level_5_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT) && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_5 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_5_Btn);
                MakePopUpInvisible();
                onUILevel_5 = false;
            }
            #endregion

            #region Level 6 Button
            if (Utility.isAonB(mousePos, Level_6_Btn.pos.position, TexSize_6.x, TexSize_6.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 7 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Libra", 7);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_6_Btn);
                    //audioType.playSFX("UIHover");
                    MakePopUpVisible();
                    onUILevel_6 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_6 = false;
                    }

                    return;
                }
                if (!onUILevel_6 && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("UIHover");
                    onUILevel_6 = true;
                }
                toggleHighlightLevelButton(true, Level_6_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT) && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_6 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_6_Btn);
                MakePopUpInvisible();
                onUILevel_6 = false;
            }
            #endregion

            #region Level 7 Button
            if (Utility.isAonB(mousePos, Level_7_Btn.pos.position, TexSize_7.x, TexSize_7.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                //Console.WriteLine("Mouse over Level 8 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Libra", 8);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_7_Btn);
                    //audioType.playSFX("UIHover");

                    onUILevel_7 = false;

                    Console.WriteLine("Mouse over Level 8 Button");
                    MakePopUpVisible();

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_7 = false;
                    }

                    return;
                }

                if (!onUILevel_7 && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("UIHover");
                    onUILevel_7 = true;
                }
                toggleHighlightLevelButton(true, Level_7_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT) && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_7 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_7_Btn);
                onUILevel_7 = false;
                MakePopUpInvisible();
            }
            #endregion

            #region Back Button
            if (Utility.isAonB(mousePos, back_Btn.pos.position, TexSize_backBtn.x, TexSize_backBtn.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("hello");
                if (!onUILevel_back && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("UIHover");
                    onUILevel_back = true;
                }
                toggleHighlightLevelButton(true, back_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT) && newTex.textureName != "Button Level_Locked")
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_back = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, back_Btn);
                onUILevel_back = false;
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

        #region Change Button States
        void toggleHighlightLevelButton(bool isHighlight, positionComponentType button)
        {
            textureComponentType tileTex = button.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (newTex.textureName == "Button Level_NewLevel_Normal" && isHighlight)
            {
                newTex.textureName = "Button Level_NewLevel_Click";
            }
            else if (newTex.textureName == "Button Level_NewLevel_Click" && !isHighlight)
            {
                newTex.textureName = "Button Level_NewLevel_Normal";
            }
            else if (newTex.textureName == "Button Level_CompletedLevel_Normal" && isHighlight)
            {
                newTex.textureName = "Button Level_CompletedLevel_Clicked";
            }
            else if (newTex.textureName == "Button Level_CompletedLevel_Clicked" && !isHighlight)
            {
                newTex.textureName = "Button Level_CompletedLevel_Normal";
            }
            else if (newTex.textureName == "BackSelected" && isHighlight)
            {
                newTex.textureName = "BackSelected_Glow";
            }
            else if (newTex.textureName == "BackSelected_Glow" && !isHighlight)
            {
                newTex.textureName = "BackSelected";
            }
            else
            {
                return;
            }


            tileTex.texture = newTex;


        }
        #endregion

        private void enterTransitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region cam movement
            vector2DType camPosition;
            cameraType.getPosition(out camPosition);

            float t = (transitionTime == 0.0f) ? 1.0f : (float)(accumulatedTime / transitionTime);
            t = t > 1.0f ? 1.0f : t;
            float easeOutT = t * (2.0f - t);

            camPosition.y = defaultCamPosition.y * easeOutT;
            cameraType.setPosition(camPosition);
            #endregion
        }

        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            //#region Visual Transition
            //colorComponentType colorClass = entities[0].getComponent<colorComponentType>();
            //colorType color = colorClass.color;
            //color.a = (float)(accumulatedTime / transitionTime);
            //colorClass.color = color;
            //#endregion

            //#region Audio Transition
            //if (accumulatedTime > transitionTime - 0.5)
            //{
            //    audioType.stopBGM();
            //    accumulatedTime = transitionTime - 0.5;
            //}
            //audioType.setBGMVolAtTransition(audioType.getBGMVol() * (1.0f - accumulatedTime / (transitionTime - 0.5)));
            //#endregion
        }
        private void backTransitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region cam movement
            vector2DType camPosition;
            cameraType.getPosition(out camPosition);

            float t = (transitionTime == 0.0f) ? 1.0f : (float)(accumulatedTime / transitionTime);
            t = t > 1.0f ? 1.0f : t;
            float easeOutT = t * (2.0f - t);

            camPosition.y = defaultCamPosition.y * (1.0f - easeOutT);
            cameraType.setPosition(camPosition);
            #endregion
        }


        private Dictionary<levelstatus, string> levelTextures = new Dictionary<levelstatus, string>()
        {
            { levelstatus.kIncomplete, "Button Level_NewLevel_Normal" },
            { levelstatus.kCompleted, "Button Level_CompletedLevel_Normal" },
            { levelstatus.kUnavailable, "Button Level_Locked" }
        };

        private Dictionary<int, positionComponentType> levelButtons = new Dictionary<int, positionComponentType>();
        private entityType[] levelNumbers = new entityType[8];

        private void InitializeButtons()
        {
            levelButtons[0] = Level_1_Btn;
            levelButtons[1] = Level_2_Btn;
            levelButtons[2] = Level_3_Btn;
            levelButtons[3] = Level_41_Btn;
            levelButtons[4] = Level_42_Btn;
            levelButtons[5] = Level_5_Btn;
            levelButtons[6] = Level_6_Btn;
            levelButtons[7] = Level_7_Btn;
        }

        private void InitializeNumbers()
        {
            levelNumbers[0] = refEntity[11];
            levelNumbers[1] = refEntity[12];
            levelNumbers[2] = refEntity[13];
            levelNumbers[3] = refEntity[14];
            levelNumbers[4] = refEntity[15];
            levelNumbers[5] = refEntity[16];
            levelNumbers[6] = refEntity[17];
            levelNumbers[7] = refEntity[18];
        }

        private void UpdateLevelTextures(string stage)
        {
            bool allLevelsCompleted = true; // Track if all levels are completed

            foreach (var entry in levelButtons)
            {
                int level = entry.Key + 1;
                positionComponentType button = entry.Value;


                // Get the level status from the ProgressionController
                levelstatus status = ProgressionController.Instance.getLevelStatus(stage, level);

                // If at least one level is not completed, set flag to false
                if (status != levelstatus.kCompleted)
                {
                    allLevelsCompleted = false;
                }

                // Get the correct texture based on the status
                if (levelTextures.TryGetValue(status, out string fileName))
                {
                    ApplyTexture(button, fileName);
                    Console.WriteLine($"Stage: {stage}, Level {level} -> Texture: {fileName}\n Value: {button}");
                }

                // Hide numbers if they are unavailable
                colorComponentType numberColor = levelNumbers[level - 1].getComponent<colorComponentType>();
                colorType color = numberColor.color;
                if (status == levelstatus.kUnavailable)
                {
                    color.a = 0;
                    numberColor.color = color;
                }
                // Show numbers otherwise
                else
                {
                    color.a = 1;
                    numberColor.color = color;
                }
            }
            //If Level 8 is completed, transition back to Stage Select
            if (allLevelsCompleted)
            {
                Console.WriteLine("All levels completed! Transitioning to Stage Select...");
            }
        }

        private void ApplyTexture(positionComponentType button, string fileName)
        {
            textureComponentType tileTex = button.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = fileName;
            tileTex.texture = newTex;
        }

        private void MakePopUpVisible()
        {
            colorComponentType colorClass = refEntity[9].getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 1;
            colorClass.color = color;
        }

        private void MakePopUpInvisible()
        {
            colorComponentType colorClass = refEntity[9].getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 0;
            colorClass.color = color;
        }

        private void  ProgressBarUpdate()
        {
            #region progress bar 1
            textureComponentType tileTex1 = progressBar_1.entity.getComponent<textureComponentType>();
            textureType newTex1 = tileTex1.texture;
            if (ProgressionController.Instance.getLevelStatus("Libra", 1) == levelstatus.kIncomplete)
            {
                newTex1.textureName = "LibraLevelSelect_NoProgress_1";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 1) == levelstatus.kCompleted  && ProgressionController.Instance.getLevelStatus("Libra",2) == levelstatus.kIncomplete)
            {
                    newTex1.textureName = "LibraLevelSelect_HalfProgress_1";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 1) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 2) == levelstatus.kCompleted)
            {
                newTex1.textureName = "LibraLevelSelect_FullProgress_1";

            }
            tileTex1.texture = newTex1;

            #endregion

            #region progress bar 2
            textureComponentType tileTex2 = progressBar_2.entity.getComponent<textureComponentType>();
            textureType newTex2 = tileTex2.texture;
            if (ProgressionController.Instance.getLevelStatus("Libra", 2) == levelstatus.kIncomplete)
            {
                newTex2.textureName = "LibraLevelSelect_NoProgress_2";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 2) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 3) == levelstatus.kIncomplete)
            {
                newTex2.textureName = "LibraLevelSelect_HalfProgress_2";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 2) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 3) == levelstatus.kCompleted)
            {
                newTex2.textureName = "LibraLevelSelect_FullProgress_2";

            }
            tileTex2.texture = newTex2;
            #endregion 

            #region progress bar 3.1 and 3.2
            textureComponentType tileTex31 = progressBar_31.entity.getComponent<textureComponentType>();
            textureType newTex31 = tileTex31.texture;
            textureComponentType tileTex32 = progressBar_32.entity.getComponent<textureComponentType>();
            textureType newTex32 = tileTex32.texture;
            if (ProgressionController.Instance.getLevelStatus("Libra", 3) == levelstatus.kIncomplete)
            {
                newTex31.textureName = "LibraLevelSelect_NoProgress_3.1";
                newTex32.textureName = "LibraLevelSelect_NoProgress_3.2";
            }
            if (ProgressionController.Instance.getLevelStatus("Libra", 3) == levelstatus.kCompleted)
            {
                newTex31.textureName = "LibraLevelSelect_HalfProgress_3.1";
                newTex32.textureName = "LibraLevelSelect_HalfProgress_3.2";
            }
            if (ProgressionController.Instance.getLevelStatus("Libra", 3) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 4) == levelstatus.kCompleted)
            {
                newTex31.textureName = "LibraLevelSelect_FullProgress_3.1";

            }
            if (ProgressionController.Instance.getLevelStatus("Libra", 3) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 5) == levelstatus.kCompleted)
            {
                newTex32.textureName = "LibraLevelSelect_FullProgress_3.2";

            }
            tileTex31.texture = newTex31;
            tileTex32.texture = newTex32;
            #endregion 

            #region progress bar 4
            textureComponentType tileTex4 = progressBar_4.entity.getComponent<textureComponentType>();
            textureType newTex4 = tileTex4.texture;
            if (ProgressionController.Instance.getLevelStatus("Libra", 4) == levelstatus.kIncomplete)
            {
                newTex4.textureName = "LibraLevelSelect_NoProgress_4";
            }
             if (ProgressionController.Instance.getLevelStatus("Libra", 4) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 5) == levelstatus.kIncomplete)
            {
                newTex4.textureName = "LibraLevelSelect_HalfProgress_ 4 to 5";
            }
            if (ProgressionController.Instance.getLevelStatus("Libra", 5) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 4) == levelstatus.kIncomplete)
            {
                newTex4.textureName = "LibraLevelSelect_HalfProgress_5 to 4";
            }
            if (ProgressionController.Instance.getLevelStatus("Libra", 4) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 5) == levelstatus.kCompleted)
            {
                newTex4.textureName = "LibraLevelSelect_FullProgress_4";

            }
            tileTex4.texture = newTex4;
            #endregion 

            #region progress bar 5.1
            textureComponentType tileTex51 = progressBar_51.entity.getComponent<textureComponentType>();
            textureType newTex51 = tileTex51.texture;
            if (ProgressionController.Instance.getLevelStatus("Libra", 4) == levelstatus.kIncomplete)
            {
                newTex51.textureName = "LibraLevelSelect_NoProgress_5.1";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 4) == levelstatus.kCompleted && 
                    (ProgressionController.Instance.getLevelStatus("Libra", 6) == levelstatus.kIncomplete || ProgressionController.Instance.getLevelStatus("Libra", 6) == levelstatus.kUnavailable))
            {
                newTex51.textureName = "LibraLevelSelect_HalfProgress_5.1";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 4) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 6) == levelstatus.kCompleted)
            {
                newTex51.textureName = "LibraLevelSelect_FullProgress_5.1";

            }
            tileTex51.texture = newTex51;
            #endregion 

            #region progress bar 5.2
            textureComponentType tileTex52 = progressBar_52.entity.getComponent<textureComponentType>();
            textureType newTex52 = tileTex52.texture;
            if (ProgressionController.Instance.getLevelStatus("Libra", 5) == levelstatus.kIncomplete)
            {
                newTex52.textureName = "LibraLevelSelect_NoProgress_5.2";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 5) == levelstatus.kCompleted &&
                    (ProgressionController.Instance.getLevelStatus("Libra", 6) == levelstatus.kIncomplete || ProgressionController.Instance.getLevelStatus("Libra", 6) == levelstatus.kUnavailable))
            {
                newTex52.textureName = "LibraLevelSelect_HalfProgress_5.2";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 5) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 6) == levelstatus.kCompleted)
            {
                newTex52.textureName = "LibraLevelSelect_FullProgress_5.2";

            }
            tileTex52.texture = newTex52;
            #endregion

            #region progress bar 6
            textureComponentType tileTex6 = progressBar_6.entity.getComponent<textureComponentType>();
            textureType newTex6 = tileTex6.texture;
            if (ProgressionController.Instance.getLevelStatus("Libra", 6) == levelstatus.kIncomplete)
            {
                newTex6.textureName = "LibraLevelSelect_NoProgress_6";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 6) == levelstatus.kCompleted &&
                    (ProgressionController.Instance.getLevelStatus("Libra", 7) == levelstatus.kIncomplete || ProgressionController.Instance.getLevelStatus("Libra", 7) == levelstatus.kUnavailable))
            {
                newTex6.textureName = "LibraLevelSelect_HalfProgress_6";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 6) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 7) == levelstatus.kCompleted)
            {
                newTex6.textureName = "LibraLevelSelect_FullProgress_6";

            }
            tileTex6.texture = newTex6;
            #endregion

            #region progress bar 7
            textureComponentType tileTex7 = progressBar_7.entity.getComponent<textureComponentType>();
            textureType newTex7 = tileTex7.texture;
            if (ProgressionController.Instance.getLevelStatus("Libra", 7) == levelstatus.kIncomplete)
            {
                newTex7.textureName = "LibraLevelSelect_NoProgress_7";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 7) == levelstatus.kCompleted &&
                    (ProgressionController.Instance.getLevelStatus("Libra", 8) == levelstatus.kIncomplete || ProgressionController.Instance.getLevelStatus("Libra", 8) == levelstatus.kUnavailable))
            {
                newTex7.textureName = "LibraLevelSelect_HalfProgress_7";
            }
            else if (ProgressionController.Instance.getLevelStatus("Libra", 7) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Libra", 8) == levelstatus.kCompleted)
            {
                newTex7.textureName = "LibraLevelSelect_FullProgress_7";

            }
            tileTex7.texture = newTex7;
            #endregion 



        }

        void HighlightGeminiButton()
        {
            textureComponentType tileTex = geminiBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (!ProgressionController.AreAllLevelsCompleted("Libra", 8))
            {
                newTex.textureName = "Stage_Button_Locked";
            }
            else
            {
                newTex.textureName = "Stage_Button_Gemini";
            }
            tileTex.texture = newTex;
        }
   
        void HighlightAquariusButton()
        {
            textureComponentType tileTex = aquariusBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (!ProgressionController.AreAllLevelsCompleted("Gemini", 8))
            {
                newTex.textureName = "Stage_Button_Locked";
            }
            else
            {
                newTex.textureName = "Stage_Button_Aquarius";
            }
            tileTex.texture = newTex;
        }
    }


}
