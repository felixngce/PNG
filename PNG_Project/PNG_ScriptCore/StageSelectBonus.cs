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
    public class StageSelectBonus : entityType
    {
        

        entityType[] refEntity = null;
        entityType[] transEntity = null;

        bool transitToLevel_1 = false;
        bool onUILevel_1 = false;

        bool transitToLevel_2 = false;
        bool onUILevel_2 = false;

        bool transitToLevel_3 = false;
        bool onUILevel_3 = false;

        bool transitToLevel_back = false;
        bool onUILevel_back = false;

        //bool transitToBonusLevelSelect = false;
       // bool onUILevel_Bonus = false;



        private positionComponentType Level_1_Btn;
        private positionComponentType Level_2_Btn;
        private positionComponentType Level_3_Btn;
       
        private positionComponentType back_Btn;
       

        private vector2DType TexSize_1;
        private vector2DType TexSize_2;
        private vector2DType TexSize_3;

        
        private vector2DType TexSize_backBtn;
        

        void onCreate()
        {
            

            transitToLevel_1 = false;
            transitToLevel_2 = false;
            transitToLevel_3 = false;
            transitToLevel_back = false;

            getReferencedEntities(ref refEntity);

            Level_1_Btn = refEntity[0].getComponent<positionComponentType>();
            refEntity[0].getTextureSize(out TexSize_1);

            Level_2_Btn = refEntity[1].getComponent<positionComponentType>();
            refEntity[1].getTextureSize(out TexSize_2);

            Level_3_Btn = refEntity[2].getComponent<positionComponentType>();
            refEntity[2].getTextureSize(out TexSize_3);


            back_Btn = refEntity[3].getComponent<positionComponentType>();
            refEntity[3].getTextureSize(out TexSize_backBtn);


            cameraType.setPosition(cameraType.defaultCameraPos);

            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(audioType.getBGMVol());


        }

        void onUpdate(double dt)
        {
            
            #region Start Game
            if (transitToLevel_1)
            {

                sceneType.endSceneTransition("Game_Bonus-1", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_2)
            {

                sceneType.endSceneTransition("Game_Bonus-2", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            if (transitToLevel_3)
            {

                sceneType.endSceneTransition("Game_Bonus-3", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }
            
            if (transitToLevel_back)
            {

                sceneType.endSceneTransition("Stage_Select", transitionFunction, transEntity, dt, 0);

                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                return;
            }

            #endregion


            #region UI
            inputType.getCurMousePos(out vector2DType mousePos);
            #region Level 1 Button
            if (Utility.isAonB(mousePos, Level_1_Btn.pos.position, TexSize_1.x, TexSize_1.y))
            {

                if (!onUILevel_1)
                {
                    audioType.playSFX("UIHover");
                    //hoverForNumberOfLevelsCompleted("Aquarius", 8);
                    Console.WriteLine("i am hovering");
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
                onUILevel_1 = false;
            }
            #endregion

            #region Level 2 Button
            if (Utility.isAonB(mousePos, Level_2_Btn.pos.position, TexSize_2.x, TexSize_2.y))
            {

                if (!onUILevel_2)
                {
                    audioType.playSFX("UIHover");
                    //hoverForNumberOfLevelsCompleted("Aquarius", 8);
                    //Console.WriteLine("i am hovering");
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
                onUILevel_2 = false;
            }
            #endregion

            #region Level 3 Button
            if (Utility.isAonB(mousePos, Level_3_Btn.pos.position, TexSize_3.x, TexSize_3.y))
            {

                if (!onUILevel_3)
                {
                    audioType.playSFX("UIHover");
                    //hoverForNumberOfLevelsCompleted("Aquarius", 8);
                    //Console.WriteLine("i am hovering");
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
                onUILevel_3 = false;
            }
            #endregion


            #region Back Button
            if (Utility.isAonB(mousePos, back_Btn.pos.position, TexSize_backBtn.x, TexSize_backBtn.y))
            {
                textureComponentType tileTex = getComponent<textureComponentType>();
                textureType newTex = tileTex.texture;
                Console.WriteLine("hello");
                if (!onUILevel_back )
                {
                    audioType.playSFX("UIHover");
                    onUILevel_back = true;
                }
                toggleHighlightLevelButton(true, back_Btn);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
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

            if (newTex.textureName == "Bonus_Level_Button" && isHighlight)
            {
                newTex.textureName = "Bonus_Level_Button_Glow";
            }
            else if (newTex.textureName == "Bonus_Level_Button_Glow" && !isHighlight)
            {
                newTex.textureName = "Bonus_Level_Button";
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



       
    }


}
