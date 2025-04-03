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
\brief this is cs for the stage select for gemini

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
    public class StageSelectGemini : entityType
    {

        entityType[] refEntity = null;
        entityType[] transEntity = null;


        bool transitToLevel_1 = false;
        bool onUILevel_1 = false;

        bool transitToLevel_2 = false;
        bool onUILevel_2 = false;

        bool transitToLevel_3 = false;
        bool onUILevel_3 = false;

        bool transitToLevel_4 = false;
        bool onUILevel_4 = false;

        bool transitToLevel_5 = false;
        bool onUILevel_5 = false;

        bool transitToLevel_6 = false;
        bool onUILevel_6 = false;

        bool transitToLevel_7 = false;
        bool onUILevel_7 = false;

        bool transitToLevel_8 = false;
        bool onUILevel_8 = false;

        bool transitToLevel_9 = false;
        bool onUILevel_9 = false;

        bool transitToLevel_10 = false;
        bool onUILevel_10 = false;

        bool transitToLevel_11 = false;
        bool onUILevel_11 = false;

        bool transitToLevel_12 = false;
        bool onUILevel_12 = false;

        bool transitToLevel_back = false;
        bool onUILevel_back = false;


        private positionComponentType Level_1_Btn;
        private positionComponentType Level_2_Btn;
        private positionComponentType Level_3_Btn;
        private positionComponentType Level_4_Btn;
        private positionComponentType Level_5_Btn;
        private positionComponentType Level_6_Btn;
        private positionComponentType Level_7_Btn;
        private positionComponentType Level_8_Btn;
       /* private positionComponentType Level_9_Btn;
        private positionComponentType Level_10_Btn;
        private positionComponentType Level_11_Btn;
        private positionComponentType Level_12_Btn;*/
        private positionComponentType back_Btn;
        private positionComponentType LevelLockPopUp;
        private positionComponentType blackScreen;
        private positionComponentType progressBar_1;
        private positionComponentType progressBar_2;
        private positionComponentType progressBar_3;
        private positionComponentType progressBar_4;
        private positionComponentType progressBar_5;
        private positionComponentType progressBar_6;
        private positionComponentType progressBar_7;

        private vector2DType TexSize_1;
        private vector2DType TexSize_2;
        private vector2DType TexSize_3;
        private vector2DType TexSize_4;
        private vector2DType TexSize_5;
        private vector2DType TexSize_6;
        private vector2DType TexSize_7;
        private vector2DType TexSize_8;
       /* private vector2DType TexSize_9;
        private vector2DType TexSize_10;
        private vector2DType TexSize_11;
        private vector2DType TexSize_12;*/
        private vector2DType TexSize_backBtn;
        private vector2DType LevelLockPopUpTexSize;
        private vector2DType blackScreenTexSize;
        private vector2DType progressBarTexSize_1;
        private vector2DType progressBarTexSize_2;
        private vector2DType progressBarTexSize_3;
        private vector2DType progressBarTexSize_4;
        private vector2DType progressBarTexSize_5;
        private vector2DType progressBarTexSize_6;
        private vector2DType progressBarTexSize_7;



        vector2DType currentCameraPos;
        //public static vector2DType defaultCameraPos = new vector2DType(0.0f, 0.0f);

        float targetY = 0.0f;
        float camSpeed = 5.0f;

        public static bool camTransit = true;
        bool isCameraMovingBack = false;


        void onCreate()
        {

            transitToLevel_1 = false;
            transitToLevel_2 = false;
            transitToLevel_3 = false;
            transitToLevel_4 = false;
            transitToLevel_5 = false;
            transitToLevel_6 = false;
            transitToLevel_7 = false;
            transitToLevel_8 = false;
           /* transitToLevel_9 = false;
            transitToLevel_10 = false;
            transitToLevel_11 = false;
            transitToLevel_12 = false;*/
            transitToLevel_back = false;

            getReferencedEntities(ref refEntity);

            Level_1_Btn = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out TexSize_1);

            Level_2_Btn = refEntity[1].getComponent<positionComponentType>();
            refEntity[1].getTextureSize(out TexSize_2);

            Level_3_Btn = refEntity[2].getComponent<positionComponentType>();
            refEntity[2].getTextureSize(out TexSize_3);

            Level_4_Btn = refEntity[3].getComponent<positionComponentType>();
            refEntity[3].getTextureSize(out TexSize_4);

            Level_5_Btn = refEntity[4].getComponent<positionComponentType>();
            refEntity[4].getTextureSize(out TexSize_5);

            Level_6_Btn = refEntity[5].getComponent<positionComponentType>();
            refEntity[5].getTextureSize(out TexSize_6);

            Level_7_Btn = refEntity[6].getComponent<positionComponentType>();
            refEntity[6].getTextureSize(out TexSize_7);

            Level_8_Btn = refEntity[7].getComponent<positionComponentType>();
            refEntity[7].getTextureSize(out TexSize_8);

           /* Level_9_Btn = refEntity[8].getComponent<positionComponentType>();
            refEntity[8].getTextureSize(out TexSize_9);

            Level_10_Btn = refEntity[9].getComponent<positionComponentType>();
            refEntity[9].getTextureSize(out TexSize_10);

            Level_11_Btn = refEntity[10].getComponent<positionComponentType>();
            refEntity[10].getTextureSize(out TexSize_11);

            Level_12_Btn = refEntity[11].getComponent<positionComponentType>();
            refEntity[11].getTextureSize(out TexSize_12); */

            back_Btn = refEntity[8].getComponent<positionComponentType>();
            refEntity[8].getTextureSize(out TexSize_backBtn);

            LevelLockPopUp = refEntity[9].getComponent<positionComponentType>();
            refEntity[9].getTextureSize(out LevelLockPopUpTexSize);

            blackScreen = refEntity[10].getComponent<positionComponentType>();
            refEntity[10].getTextureSize(out blackScreenTexSize);

            Array.Resize(ref transEntity, refEntity.Count() - 10);
            transEntity[0] = refEntity[10];

            MakePopUpInvisible();
            InitializeButtons();
            InitializeNumbers();
            progressBar_1 = refEntity[19].getComponent<positionComponentType>();
            refEntity[19].getTextureSize(out progressBarTexSize_1);

            progressBar_2 = refEntity[20].getComponent<positionComponentType>();
            refEntity[20].getTextureSize(out progressBarTexSize_2);

            progressBar_3 = refEntity[21].getComponent<positionComponentType>();
            refEntity[21].getTextureSize(out progressBarTexSize_3);

            progressBar_4 = refEntity[22].getComponent<positionComponentType>();
            refEntity[22].getTextureSize(out progressBarTexSize_4);

            progressBar_5 = refEntity[23].getComponent<positionComponentType>();
            refEntity[23].getTextureSize(out progressBarTexSize_5);

            progressBar_6 = refEntity[24].getComponent<positionComponentType>();
            refEntity[24].getTextureSize(out progressBarTexSize_6);

            progressBar_7 = refEntity[25].getComponent<positionComponentType>();
            refEntity[25].getTextureSize(out progressBarTexSize_7);

            UpdateLevelTextures("Gemini"); // Example stage
           

            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(audioType.getBGMVol());
        }

        void onUpdate(double dt)
        {
            
            //Console.WriteLine("nihao");
            #region Start Game
            if (transitToLevel_1)
            {

                sceneType.endSceneTransition("Game_Gemini-1", transitionFunction, transEntity, dt, 0);
                
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToLevel_2)
            {

                sceneType.endSceneTransition("Game_Gemini-2", transitionFunction, transEntity, dt, 0);
   
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToLevel_3)
            {

                sceneType.endSceneTransition("Game_Gemini-3", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToLevel_4)
            {

                sceneType.endSceneTransition("Game_Gemini-4", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToLevel_5)
            {

                sceneType.endSceneTransition("Game_Gemini-5", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToLevel_6)
            {

                sceneType.endSceneTransition("Game_Gemini-6", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToLevel_7)
            {

                sceneType.endSceneTransition("Game_Gemini-7", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToLevel_8)
            {

                sceneType.endSceneTransition("Game_Gemini-8", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

          /*  if (transitToLevel_9)
            {

                sceneType.endSceneTransition("Game_Gemini-9", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_10)
            {

                sceneType.endSceneTransition("Game_Gemini-10", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            if (transitToLevel_11)
            {

                sceneType.endSceneTransition("Game_Gemini-11", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_12)
            {

                sceneType.endSceneTransition("Game_Gemini-12", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }*/
            if (transitToLevel_back)
            {


                sceneType.endSceneTransition("Stage_Select", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            
            #endregion


            #region Camera Movement
            if (!camTransit)
            {
                float x = 0.0f;
                float y = -(1300.0f);
                cameraType.setPosition(x, y);
            }

            else
            {
                cameraType.getPosition(out currentCameraPos);
                targetY = currentCameraPos.y + 10.0f;

                if (currentCameraPos.y > -(1300.0f))
                {
                    currentCameraPos.y -= camSpeed * 2;

                    // Clamp to the target position to prevent overshooting
                    if (currentCameraPos.y > targetY)
                    {
                        currentCameraPos.y = targetY;
                    }

                    cameraType.setPosition(currentCameraPos);
                }

            }

            if (isCameraMovingBack)
            {

                cameraType.getPosition(out currentCameraPos);
                if (currentCameraPos.y < 0.0f)
                {
                    currentCameraPos.y += camSpeed * 2;

                    // Clamp to the target position to prevent overshooting
                    if (currentCameraPos.y < targetY)
                    {
                        currentCameraPos.y = targetY;
                    }

                    cameraType.setPosition(currentCameraPos);
                }
                cameraType.getPosition(out currentCameraPos);
                if ((currentCameraPos.y - targetY) == 0.00f)
                {
                    transitToLevel_back = true;
                    isCameraMovingBack = false; // stop further movement
                }

            }


            #endregion


            #region UI
            inputType.getCurMousePos(out vector2DType mousePos);
            //mousePos.y -= 1060f;
            #region Level 1 Button
            if (Utility.isAonB(mousePos, Level_1_Btn.pos, TexSize_1.x, TexSize_1.y))
            {


                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 1 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 1);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_1_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_1 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");
                        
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
            if (Utility.isAonB(mousePos, Level_2_Btn.pos, TexSize_2.x, TexSize_2.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 2 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 2);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_2_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_2 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_2 = false;
                    }

                    return;
                }
                if (!onUILevel_2)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_2 = true;
                }
                toggleHighlightLevelButton(true, Level_2_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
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
            if (Utility.isAonB(mousePos, Level_3_Btn.pos, TexSize_3.x, TexSize_3.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 3 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 3);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_3_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    Console.WriteLine("yooooooo");
                    onUILevel_3 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_3 = false;
                    }

                    return;
                }
                if (!onUILevel_3)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_3 = true;
                }
                toggleHighlightLevelButton(true, Level_3_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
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

            #region Level 4 Button
            if (Utility.isAonB(mousePos, Level_4_Btn.pos, TexSize_4.x, TexSize_4.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 4 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 4);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_4_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    Console.WriteLine("yooooooo");
                    onUILevel_4 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_4 = false;
                    }

                    return;
                }
                else {
                    if (!onUILevel_4)
                    {
                        audioType.playSFX("UIHover");
                        onUILevel_4 = true;
                    }
                    toggleHighlightLevelButton(true, Level_4_Btn);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        audioType.playSFX("StartGame");
                        transitToLevel_4 = true;
                    }
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_4_Btn);
                MakePopUpInvisible();
                onUILevel_4 = false;
            }
            #endregion

            #region Level 5 Button
            if (Utility.isAonB(mousePos, Level_5_Btn.pos, TexSize_5.x, TexSize_5.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 5 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 5);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_5_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_5 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_5 = false;
                    }

                    return;
                }
                if (!onUILevel_5)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_5 = true;
                }
                toggleHighlightLevelButton(true, Level_5_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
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
            if (Utility.isAonB(mousePos, Level_6_Btn.pos, TexSize_6.x, TexSize_6.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 6 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 6);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_6_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_6 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_6 = false;
                    }

                    return;
                }
                if (!onUILevel_6)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_6 = true;
                }
                toggleHighlightLevelButton(true, Level_6_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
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
            if (Utility.isAonB(mousePos, Level_7_Btn.pos, TexSize_7.x, TexSize_7.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 7 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 7);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_7_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_7 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_7 = false;
                    }

                    return;
                }
                if (!onUILevel_7)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_7 = true;
                }
                toggleHighlightLevelButton(true, Level_7_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_7 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_7_Btn);
                MakePopUpInvisible();
                onUILevel_7 = false;
            }
            #endregion

            #region Level 8 Button
            if (Utility.isAonB(mousePos, Level_8_Btn.pos, TexSize_8.x, TexSize_8.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 8 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 8);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_8_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_8 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_8 = false;
                    }

                    return;
                }
                if (!onUILevel_8)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_8 = true;
                }
                toggleHighlightLevelButton(true, Level_8_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_8 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_8_Btn);
                MakePopUpInvisible();
                onUILevel_8 = false;
            }
            #endregion

            #region deleted level buttons
            /*
            #region Level 9 Button
            if (Utility.isAonB(mousePos, Level_9_Btn.pos, TexSize_9.x, TexSize_9.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 9 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 9);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_9_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_9 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_9 = false;
                    }

                    return;
                }
                if (!onUILevel_9)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_9 = true;
                }
                toggleHighlightLevelButton(true, Level_9_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_9 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_9_Btn);
                MakePopUpInvisible();
                onUILevel_9 = false;
            }
            #endregion


            #region Level 10 Button
            if (Utility.isAonB(mousePos, Level_10_Btn.pos, TexSize_10.x, TexSize_10.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 10 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 10);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_10_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_10 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_10 = false;
                    }

                    return;
                }
                if (!onUILevel_10)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_10 = true;
                }
                toggleHighlightLevelButton(true, Level_10_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_10 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_10_Btn);
                MakePopUpInvisible();
                onUILevel_10 = false;
            }
            #endregion

            #region Level 11 Button
            if (Utility.isAonB(mousePos, Level_11_Btn.pos, TexSize_11.x, TexSize_11.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 11 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 11);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_11_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_11 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_11 = false;
                    }

                    return;
                }
                if (!onUILevel_11)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_11 = true;
                }
                toggleHighlightLevelButton(true, Level_11_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_11 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_11_Btn);
                MakePopUpInvisible();
                onUILevel_11 = false;
            }
            #endregion

            #region Level 12 Button
            if (Utility.isAonB(mousePos, Level_12_Btn.pos, TexSize_12.x, TexSize_12.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("Mouse over Level 12 Button");


                levelstatus status = ProgressionController.Instance.getLevelStatus("Gemini", 12);


                if (status == levelstatus.kUnavailable)
                {
                    toggleHighlightLevelButton(false, Level_12_Btn);
                    MakePopUpVisible();
                    //audioType.playSFX("UIHover");
                    onUILevel_12 = false;
                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        Console.WriteLine("no access");

                        transitToLevel_12 = false;
                    }

                    return;
                }
                if (!onUILevel_12)
                {
                    audioType.playSFX("UIHover");
                    onUILevel_12 = true;
                }
                toggleHighlightLevelButton(true, Level_12_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    transitToLevel_12 = true;
                }
            }
            else
            {
                toggleHighlightLevelButton(false, Level_12_Btn);
                MakePopUpInvisible();
                onUILevel_12 = false;
            }
            #endregion
            */
            #endregion
            #region Back Button
            if (Utility.isAonB(mousePos, back_Btn.pos, TexSize_backBtn.x, TexSize_backBtn.y))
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
                   

                    #region Camera Movement
                    cameraType.getPosition(out currentCameraPos);
                    targetY = currentCameraPos.y + 1300.0f;

                    isCameraMovingBack = true;




                    #endregion
                }
            }
            else
            {
                toggleHighlightLevelButton(false, back_Btn);
                onUILevel_back = false;
            }
            #endregion

            #endregion
            ProgressBarUpdate();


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
            audioType.setBGMVolAtTransition(audioType.getBGMVol() * (1.0f - accumulatedTime / (transitionTime - 0.5)));
            #endregion
        }

        #region Change Button States
        void toggleHighlightLevelButton(bool isHighlight, positionComponentType button)
        {
            textureComponentType tileTex = button.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;

            if (newTex.textureName == "Button Level_NewLevel_Normal Small" && isHighlight)
            {
                newTex.textureName = "Button Level_NewLevel_Click Small";
            }
            else if (newTex.textureName == "Button Level_NewLevel_Click Small" && !isHighlight)
            {
                newTex.textureName = "Button Level_NewLevel_Normal Small";
            }
            else if (newTex.textureName == "Button Level_CompletedLevel_Normal Small" && isHighlight)
            {
                newTex.textureName = "Button Level_CompletedLevel_Clicked Small";
            }
            else if (newTex.textureName == "Button Level_CompletedLevel_Clicked Small" && !isHighlight)
            {
                newTex.textureName = "Button Level_CompletedLevel_Normal Small";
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



        private Dictionary<levelstatus, string> levelTextures = new Dictionary<levelstatus, string>()
        {
            { levelstatus.kIncomplete, "Button Level_NewLevel_Normal Small" },
            { levelstatus.kCompleted, "Button Level_CompletedLevel_Normal Small" },
            { levelstatus.kUnavailable, "Button Level_Locked Small" }
        };

        private Dictionary<int, positionComponentType> levelButtons = new Dictionary<int, positionComponentType>();
        private entityType[] levelNumbers = new entityType[12];

        private void InitializeButtons()
        {
            levelButtons[0] = Level_1_Btn;
            levelButtons[1] = Level_2_Btn;
            levelButtons[2] = Level_3_Btn;
            levelButtons[3] = Level_4_Btn;
            levelButtons[4] = Level_5_Btn;
            levelButtons[5] = Level_6_Btn;
            levelButtons[6] = Level_7_Btn;
            levelButtons[7] = Level_8_Btn;
          /*  levelButtons[8] = Level_9_Btn;
            levelButtons[9] = Level_10_Btn;
            levelButtons[10] = Level_11_Btn;
            levelButtons[11] = Level_12_Btn;*/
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
           /* levelNumbers[8] = refEntity[23];
            levelNumbers[9] = refEntity[24];
            levelNumbers[10] = refEntity[25];
            levelNumbers[11] = refEntity[26];*/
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
                //Console.WriteLine("All levels completed! Transitioning to Stage Select...");
                //sceneType.endSceneTransition("Stage_Select", transitionFunction, transEntity, 1, 0);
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
            Console.WriteLine("i am pop up");
        }

        private void MakePopUpInvisible()
        {
            colorComponentType colorClass = refEntity[9].getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 0;
            colorClass.color = color;
        }

        private void ProgressBarUpdate()
        {
            #region progress bar 1
            textureComponentType tileTex1 = progressBar_1.entity.getComponent<textureComponentType>();
            textureType newTex1 = tileTex1.texture;
            if (ProgressionController.Instance.getLevelStatus("Gemini", 1) == levelstatus.kIncomplete)
            {
                newTex1.textureName = "GeminiLevelSelectt_NoProgress_1";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 1) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 2) == levelstatus.kIncomplete)
            {
                newTex1.textureName = "GeminiLevelSelect_HalfProgress_1";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 1) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 2) == levelstatus.kCompleted)
            {
                newTex1.textureName = "GeminiLevelSelect_FullProgress_1";

            }
            tileTex1.texture = newTex1;

            #endregion

            #region progress bar 2
            textureComponentType tileTex2 = progressBar_2.entity.getComponent<textureComponentType>();
            textureType newTex2 = tileTex2.texture;
            if (ProgressionController.Instance.getLevelStatus("Gemini", 2) == levelstatus.kIncomplete)
            {
                newTex2.textureName = "GeminiLevelSelect_NoProgress_2";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 2) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 3) == levelstatus.kIncomplete)
            {
                newTex2.textureName = "GeminiLevelSelect_HalfProgress_2";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 2) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 3) == levelstatus.kCompleted)
            {
                newTex2.textureName = "GeminiLevelSelect_FullProgress_2";

            }
            tileTex2.texture = newTex2;
            #endregion

            #region progress bar 3
            textureComponentType tileTex3= progressBar_3.entity.getComponent<textureComponentType>();
            textureType newTex3= tileTex3.texture;
            if (ProgressionController.Instance.getLevelStatus("Gemini", 3) == levelstatus.kIncomplete)
            {
                newTex3.textureName = "GeminiLevelSelect_NoProgress_3";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 3) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 4) == levelstatus.kIncomplete)
            {
                newTex3.textureName = "GeminiLevelSelect_HalfProgress_3";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 3) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 4) == levelstatus.kCompleted)
            {
                newTex3.textureName = "GeminiLevelSelect_FullProgress_3";

            }
            tileTex3.texture = newTex3;
            #endregion

            #region progress bar 4
            textureComponentType tileTex4 = progressBar_4.entity.getComponent<textureComponentType>();
            textureType newTex4 = tileTex4.texture;
            if (ProgressionController.Instance.getLevelStatus("Gemini", 4) == levelstatus.kIncomplete)
            {
                newTex4.textureName = "GeminiLevelSelect_NoProgress_4";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 4) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 5) == levelstatus.kIncomplete)
            {
                newTex4.textureName = "GeminiLevelSelect_HalfProgress_4";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 4) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 5) == levelstatus.kCompleted)
            {
                newTex4.textureName = "GeminiLevelSelect_FullProgress_4";

            }
            tileTex4.texture = newTex4;
            #endregion

            #region progress bar 5
            textureComponentType tileTex5 = progressBar_5.entity.getComponent<textureComponentType>();
            textureType newTex5 = tileTex5.texture;
            if (ProgressionController.Instance.getLevelStatus("Gemini", 5) == levelstatus.kIncomplete)
            {
                newTex5.textureName = "GeminiLevelSelect_NoProgress_5";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 5) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 6) == levelstatus.kIncomplete)
            {
                newTex5.textureName = "GeminiLevelSelect_HalfProgress_5";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 5) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 6) == levelstatus.kCompleted)
            {
                newTex5.textureName = "GeminiLevelSelect_FullProgress_5";

            }
            tileTex5.texture = newTex5;
            #endregion

            #region progress bar 6
            textureComponentType tileTex6 = progressBar_6.entity.getComponent<textureComponentType>();
            textureType newTex6 = tileTex6.texture;
            if (ProgressionController.Instance.getLevelStatus("Gemini", 6) == levelstatus.kIncomplete)
            {
                newTex6.textureName = "GeminiLevelSelect_NoProgress_6";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 6) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 7) == levelstatus.kIncomplete)
            {
                newTex6.textureName = "GeminiLevelSelect_HalfProgress_6";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 6) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini",7) == levelstatus.kCompleted)
            {
                newTex6.textureName = "GeminiLevelSelect_FullProgress_6";

            }
            tileTex6.texture = newTex6;
            #endregion

            #region progress bar 7
            textureComponentType tileTex7 = progressBar_7.entity.getComponent<textureComponentType>();
            textureType newTex7 = tileTex7.texture;
            if (ProgressionController.Instance.getLevelStatus("Gemini", 7) == levelstatus.kIncomplete)
            {
                newTex7.textureName = "GeminiLevelSelect_NoProgress_7";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 7) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 8) == levelstatus.kIncomplete)
            {
                newTex7.textureName = "GeminiLevelSelect_HalfProgress_7";
            }
            else if (ProgressionController.Instance.getLevelStatus("Gemini", 7) == levelstatus.kCompleted && ProgressionController.Instance.getLevelStatus("Gemini", 8) == levelstatus.kCompleted)
            {
                newTex7.textureName = "GeminiLevelSelect_FullProgress_7";

            }
            tileTex7.texture = newTex7;
            #endregion
        }



    }
    }
