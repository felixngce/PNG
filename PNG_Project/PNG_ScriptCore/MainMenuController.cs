/* Start Header
*****************************************************************/
/*!
\file   MainMenuController.cs
\author Harriman Yuen, harriman.yuen, 2301447
        Yu XiaoTing, xiaoting.yu, 2301512
        Gan Kah Loke, g.kahloke, 2303193

\par	harriman.yuen@digipen.edu
        xiaoting.yu@digipen.edu
        g.kahloke@digipen.edu

\date   Mar 10, 2025
\brief this is cs for the main menu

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
using static System.TimeZoneInfo;

namespace png
{
    internal class MainMenuController : entityType
    {
        //public static MainMenuController instance;
        entityType[] refEntity = null;

        entityType[] transEntity = null;
        bool exiting = false;
        bool toHowToPlay = false;
        //bool onUICredits = false;
        bool onUIStart = false;
        bool onUIQuit = false;
        bool onUIYes = false;
        bool onUINo = false;
        bool onUIHowToPlay = false;
        bool onUICredits = false;
        bool onUIBack = false;

        private positionComponentType creditsBtn;
        private positionComponentType startBtn;
        private positionComponentType howToPlayBtn;
        private positionComponentType quitBtn;
        private positionComponentType yesBtn;
        private positionComponentType noBtn;
        private positionComponentType bg;
        private positionComponentType backBtn;
        private positionComponentType howToPlayBg;
        private positionComponentType creditsBg;
        private positionComponentType creditsRoll;

        private vector2DType yesTexSize;
        private vector2DType noTexSize;
        private vector2DType bgTexSize;
        private vector2DType backTexSize;
        private vector2DType howToPlayBgTexSize;
        private vector2DType creditsBgTexSize;
        private vector2DType creditsRollTexSize;

        // rolling credit init
        const float startYPos = 1950;
        const float endYPos = -1240;
        const float duration = 18.0f;
        float yPos, t, elapsedTime;

        public enum mainMenuStateType
        {
            kCredits,
            kMainMenu,
            kHowToPlay,
            kQuit
        }
        private mainMenuStateType mainMenuState = mainMenuStateType.kMainMenu;

        void onCreate()
        {
            exiting = false;
           
            getReferencedEntities(ref refEntity);

            creditsBtn = refEntity[0].getComponent<positionComponentType>();
            startBtn = refEntity[1].getComponent<positionComponentType>();
            howToPlayBtn = refEntity[16].getComponent<positionComponentType>();
            quitBtn = refEntity[2].getComponent<positionComponentType>();

            /*
             * 10: quit background
             * 11: yes button
             * 12: no button
            */

            yesBtn = refEntity[11].getComponent<positionComponentType>();
            noBtn = refEntity[12].getComponent<positionComponentType>();
            bg = refEntity[10].getComponent<positionComponentType>();
            refEntity[11].getTextureSize(out yesTexSize);
            refEntity[12].getTextureSize(out noTexSize);
            refEntity[10].getTextureSize(out bgTexSize);

            /*
             * 13: credits background
             * 14: credits roll
             * 15: back button
            */
       
            creditsBg = refEntity[13].getComponent<positionComponentType>();
            refEntity[13].getTextureSize(out creditsBgTexSize);
            backBtn = refEntity[15].getComponent<positionComponentType>();
            refEntity[15].getTextureSize(out backTexSize);
            creditsRoll = refEntity[14].getComponent<positionComponentType>();
            refEntity[14].getTextureSize(out creditsRollTexSize);

            /*
             * 17: how to play background
            */

            howToPlayBg = refEntity[17].getComponent<positionComponentType>();
            refEntity[17].getTextureSize(out howToPlayBgTexSize);

            Array.Resize(ref transEntity, refEntity.Count() - 3);
            transEntity[0] = refEntity[3];

            //Play BGM
            audioType.playBGM("MainBGM");
            audioType.setBGMVol(audioType.getBGMVol());
        }
        
        void onUpdate(double dt)
        {
            #region Start Game (MainMenu State)
            if (mainMenuState == mainMenuStateType.kMainMenu)
            {

                if (exiting)
                {
                    sceneType.endSceneTransition("Opening_Cutscene", transitionFunction, transEntity, dt, 2.5);
                }
                else if (toHowToPlay)
                {
                    sceneType.endSceneTransition("How_To_Play", transitionFunction, transEntity, dt, 0.1);
                }

                if (inputType.isKeyPressed(keycodeType.kR))
                {
                    ProgressionController.Instance.ResetProgression();
                }
            #endregion

                if (inputType.isKeyPressed(keycodeType.kR))
                {
                    ProgressionController.Instance.ResetProgression();
                }
            #region UI

                // unshow quit entity
                for (int i = 10; i <= 12; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                //Show main Entity
                for (int i = 0; i < 3; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }

                // unshow credits entity
                for (int i = 13; i <= 17; i++)
                {
                    if (i == 16) continue;
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                inputType.getCurMousePos(out vector2DType mousePos);
                getTextureSize(out vector2DType textureSize);

                if (exiting) return;


                // for credits button
                if (Utility.isAonB(mousePos, creditsBtn.pos.position, textureSize.x, textureSize.y))
                {
                    if (!onUICredits)
                    {
                        audioType.playSFX("UIHover");
                        onUICredits = true;
                    }
                    toggleHighlightCreditsButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        audioType.playSFX("UIHover");
                        mainMenuState = mainMenuStateType.kCredits;
                    }
                }
                else
                {
                    toggleHighlightCreditsButton(false);
                    onUICredits = false;
                }

                // for start button
                if (Utility.isAonB(mousePos, startBtn.pos.position, textureSize.x, textureSize.y))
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


                // for how to play button
                if (Utility.isAonB(mousePos, howToPlayBtn.pos.position, textureSize.x, textureSize.y))
                {
                    if (!onUIHowToPlay)
                    {
                        audioType.playSFX("UIHover");
                        onUIHowToPlay = true;
                    }
                    toggleHighlightHowToPlayButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        audioType.playSFX("UIHover");
                        mainMenuState = mainMenuStateType.kHowToPlay;
                    }
                }
                else
                {
                    toggleHighlightHowToPlayButton(false);
                    onUIHowToPlay = false;
                }

                // for quit button
                if (Utility.isAonB(mousePos, quitBtn.pos.position, textureSize.x, textureSize.y))
                {
                    if (!onUIQuit)
                    {
                        audioType.playSFX("UIHover");
                        onUIQuit = true;
                        Console.WriteLine("mouse on quit");
                    }
                    toggleHighlightQuitButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        audioType.playSFX("QuitGame");
                        mainMenuState = mainMenuStateType.kQuit;
                        //internalCall.quitGame();
                        // Exit Game
                        Console.WriteLine("quit is pressed");
                    }
                }
                else
                {
                    toggleHighlightQuitButton(false);
                    onUIQuit = false;
                }
            }

            #endregion

            #region quit state
            else if (mainMenuState == mainMenuStateType.kQuit)
            {

                //Show quit Entity
                for (int i = 10; i <= 12; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }

                //unshow the main menu Entity
                for (int i = 0; i < 3; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                // unshow credits entity
                for (int i = 13; i <= 15; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }


                // mouse UI
                inputType.getCurMousePos(out vector2DType mousePos);
                getTextureSize(out vector2DType textureSize);


                // on yes
                if (Utility.isAonB(mousePos, yesBtn.pos.position, yesTexSize.x, yesTexSize.y))
                {
                    if (!onUIYes)
                    {
                        audioType.playSFX("UIHover");
                        onUIYes = true;
                    }
                    toggleHighlightYesButton(true);


                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        internalCall.quitGame();
                    }
                }
                else
                {
                    toggleHighlightYesButton(false);
                    onUIYes = false;
                }


                // on no
                if (Utility.isAonB(mousePos, noBtn.pos.position, noTexSize.x, noTexSize.y))
                {
                    if (!onUINo)
                    {
                        audioType.playSFX("UIHover");
                        onUINo = true;
                    }
                    toggleHighlightNoButton(true);


                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        // go back main menu
                        mainMenuState = mainMenuStateType.kMainMenu;
                    }
                }
                else
                {
                    toggleHighlightNoButton(false);
                    onUINo = false;
                }


            }
            #endregion

            #region how to play state
            else if (mainMenuState == mainMenuStateType.kHowToPlay)
            {

                // unshow quit Entity
                for (int i = 10; i <= 12; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                //unshow the main menu Entity
                for (int i = 0; i < 3; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                // show how to play entity
                for (int i = 15; i <= 17; i++)
                {
                    if (i == 16) continue;
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }

                // mouse UI
                inputType.getCurMousePos(out vector2DType mousePos);
                getTextureSize(out vector2DType textureSize);

                // on back
                if (Utility.isAonB(mousePos, backBtn.pos.position, backTexSize.x, backTexSize.y))
                {
                    if (!onUIBack)
                    {
                        audioType.playSFX("UIHover");
                        onUIBack = true;
                    }
                    toggleHighlightBackButton(true);


                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        // go back main menu
                        mainMenuState = mainMenuStateType.kMainMenu;
                    }
                }
                else
                {
                    toggleHighlightBackButton(false);
                    onUIBack = false;
                }
            }
            #endregion

            #region credits state
            else if (mainMenuState == mainMenuStateType.kCredits)
            {

                // unshow quit Entity
                for (int i = 10; i <= 12; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                //unshow the main menu Entity
                for (int i = 0; i < 3; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }



                // roll credit
                elapsedTime += (float)dt;

                if (elapsedTime < duration)
                {
                    t = elapsedTime / duration;
                    yPos = startYPos + t * (endYPos - startYPos);
                }
                else
                {
                    yPos = endYPos; // to stop at end pos
                }

                // y pos from 0 to 1100
                positionComponentType posClass = refEntity[14].getComponent<positionComponentType>();
                posType tempPos = posClass.pos;
                tempPos.position.y = yPos;
                posClass.pos = tempPos;

                // show credits entity
                for (int i = 13; i <= 15; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }


                // mouse UI
                inputType.getCurMousePos(out vector2DType mousePos);
                getTextureSize(out vector2DType textureSize);


                // on back
                if (Utility.isAonB(mousePos, backBtn.pos.position, backTexSize.x, backTexSize.y))
                {
                    if (!onUIBack)
                    {
                        audioType.playSFX("UIHover");
                        onUIBack = true;
                    }
                    toggleHighlightBackButton(true);
                    

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        // go back main menu
                        mainMenuState = mainMenuStateType.kMainMenu;
                        elapsedTime = 0;
                        //
                        //startTime = 0; // reset start time

                    }
                }
                else
                {
                    toggleHighlightBackButton(false);
                    onUIBack = false;
                }

            }
            #endregion


        } // end update

        /*  public mainMenuStateType getMainMenuState()
          {
              Console.WriteLine("do we come to 4?");
              return mainMenuState;
          }*/
        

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

        void toggleHighlightHowToPlayButton(bool isHighlight)
        {
            textureComponentType tileTex = howToPlayBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "How_To_Play_Btn_Glow" : "How_To_Play_Btn";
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

        void toggleHighlightYesButton(bool isHighlight)
        {
            textureComponentType tileTex = yesBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "yesHover" : "YesDefault";
            tileTex.texture = newTex;

        }

        void toggleHighlightNoButton(bool isHighlight)
        {
            textureComponentType tileTex = noBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "noHover" : "NoDefault";
            tileTex.texture = newTex;

        }

        void toggleHighlightBackButton(bool isHighlight)
        {
            textureComponentType tileTex = backBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "BackButtonHighlighted" : "BackButtonDefault";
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
    }
}
