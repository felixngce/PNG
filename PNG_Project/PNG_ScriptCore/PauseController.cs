/* Start Header
*****************************************************************/
/*!
\file   PauseController.cs
\author Yu XiaoTing, xiaoting.yu, 2301512
\par	xiaoting.yu@digipen.edu

\date   Mar 10, 2025
\brief  this is cs for the pause controller and 
        option and music and sfx control

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Security.Cryptography.X509Certificates;
using System.Text;
using System.Threading.Tasks;
using static System.TimeZoneInfo;

namespace png
{
    internal class PauseMenuController : entityType
    {
        entityType[] transEntity = null;

        //0: background
        //1: Pause Text
        //2: Resume Game
        //3: Options
        //4: Quit
        //5: Arrow
        //6: options background
        //7: music
        //8: sfx
        //9: music plus
        //10: sfx plus
        //11: music minus
        //12: sfx minus
        //13: back button
        //14-23: music 1-10
        //24-33: sfx 1-10
        // 34: howtoplaybutton
        // 35: how to play bg
        // 36: how to play back btn

        entityType[] refEntity = null;
        entityType[] bgmEntity = null;
        entityType[] sfxEntity = null;

        private bool onUIResume = false;
        private bool onUIOptions = false;
        private bool onUIQuit = false;
        private bool onUIHowToPlay = false;

        private positionComponentType resumeBtn;
        private vector2DType resumeTexSize;

        private positionComponentType optionsBtn;
        private vector2DType optionTexSize;

        private positionComponentType quitBtn;
        private vector2DType quitTexSize;

        private positionComponentType howToPlayBtn;
        private vector2DType howToPlayTexSize;

        // for back button
        private bool onUIBack = false;
        private positionComponentType backBtn;
        private vector2DType backTexSize;

        private bool onUIBack2 = false;
        private positionComponentType back2Btn;
        private vector2DType back2TexSize;

        // + and - Buttons music
        private positionComponentType musicPlusButton;
        private positionComponentType musicMinusButton;
        private vector2DType musicPlusTexSize;
        private vector2DType musicMinusTexSize;
        private bool musicOnUIPlus = false;
        private bool musicOnUIMinus = false;

        // + and - Buttons sfx
        private positionComponentType sfxPlusButton;
        private positionComponentType sfxMinusButton;
        private vector2DType sfxPlusTexSize;
        private vector2DType sfxMinusTexSize;
        private bool sfxOnUIPlus = false;
        private bool sfxOnUIMinus = false;

        void onCreate()
        {
            // Get the UI button positions
            getReferencedEntities(ref refEntity);

            //Initialize bgm and sfx array
            bgmEntity = new entityType[10];
            sfxEntity = new entityType[10];
            for (int i = 0; i < 10; ++i)
            {
                bgmEntity[i] = refEntity[i + 14];
                sfxEntity[i] = refEntity[i + 24];
            }

            resumeBtn = refEntity[2].getComponent<positionComponentType>();
            optionsBtn = refEntity[3].getComponent<positionComponentType>();
            quitBtn = refEntity[4].getComponent<positionComponentType>();
            howToPlayBtn = refEntity[34].getComponent<positionComponentType>();

            refEntity[2].getTextureSize(out resumeTexSize);
            refEntity[3].getTextureSize(out optionTexSize);
            refEntity[4].getTextureSize(out quitTexSize);
            refEntity[34].getTextureSize(out howToPlayTexSize);

            // back button

            backBtn = refEntity[13].getComponent<positionComponentType>();

            refEntity[13].getTextureSize(out backTexSize);

            back2Btn = refEntity[36].getComponent<positionComponentType>();

            refEntity[36].getTextureSize(out back2TexSize);


            // Assign the + and - buttons for music
            musicPlusButton = refEntity[9].getComponent<positionComponentType>();
            musicMinusButton = refEntity[11].getComponent<positionComponentType>();

            refEntity[9].getTextureSize(out musicPlusTexSize);
            refEntity[11].getTextureSize(out musicMinusTexSize);

            // Assign the + and - buttons for sfx
            sfxPlusButton = refEntity[10].getComponent<positionComponentType>();
            sfxMinusButton = refEntity[12].getComponent<positionComponentType>();

            refEntity[10].getTextureSize(out sfxPlusTexSize);
            refEntity[12].getTextureSize(out sfxMinusTexSize);

        }

        void onUpdate(double dt)
        {
            if (gameController.Instance.getIsChecking()) return;

            #region Playing State
            if (gameController.Instance.getPauseMenuState() == gameController.pauseMenuStateType.kPlaying)
            {
                //Disable All Pause menu Entity
                for (int i = 0; i < refEntity.Count(); i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }
                //If esc pressed during playing state
                if (inputType.isKeyClicked(keycodeType.kESCAPE))
                {
                    gameController.Instance.setPauseMenuState(gameController.pauseMenuStateType.kPaused);
                    Console.WriteLine("Change to pause State");
                }
            }
            #endregion
            #region Pause State
            else if (gameController.Instance.getPauseMenuState() == gameController.pauseMenuStateType.kPaused)
            {
                //Show Pause Entity
                for (int i = 0; i < 5; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }
                

                for (int i = 34; i < 35; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }

                //unshow the options Entity
                for (int i = 5; i < 34; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                //unshow the howtoplay entity
                // 36 and 35
                
                for (int i = 35; i < 37; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                // mouse UI
                inputType.getCurMousePos(out vector2DType mousePos);
                getTextureSize(out vector2DType textureSize);

                #region Resume
                if (Utility.isAonB(mousePos, resumeBtn.pos.position, resumeTexSize.x, resumeTexSize.y))
                {
                    if (!onUIResume)
                    {
                        audioType.playSFX("UIHover");
                        onUIResume = true;
                    }
                    toggleHighlightResumeButton(true);
                    Console.WriteLine("mouse on Resume");

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        gameController.Instance.setPauseMenuState(gameController.pauseMenuStateType.kPlaying);
                        Console.WriteLine("Resume Pressed");
                    }
                }
                else
                {
                    toggleHighlightResumeButton(false);
                    onUIResume = false;
                }

                if (inputType.isKeyClicked(keycodeType.kESCAPE))
                {
                    gameController.Instance.setPauseMenuState(gameController.pauseMenuStateType.kPlaying);
                    Console.WriteLine("Resume thru esc");
                }
                #endregion

                #region Options
                if (Utility.isAonB(mousePos, optionsBtn.pos.position, optionTexSize.x, optionTexSize.y))
                {
                    Console.WriteLine("helloooooooooooooooooo");
                    if (!onUIOptions)
                    {
                        audioType.playSFX("UIHover");
                        onUIOptions = true;
                    }
                    toggleHighlightOptionsButton(true);
                    Console.WriteLine("mouse on Options");

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        gameController.Instance.setPauseMenuState(gameController.pauseMenuStateType.kOption);
                        //Console.WriteLine("Options Pressed");
                    }
                }

                else
                {
                    toggleHighlightOptionsButton(false);
                    onUIOptions = false;

                }

                
                #endregion

                #region How To Play
                if (Utility.isAonB(mousePos, howToPlayBtn.pos.position, howToPlayTexSize.x, howToPlayTexSize.y))
                {
                    //Console.WriteLine("helloooooooooooooooooo");
                    if (!onUIHowToPlay)
                    {
                        audioType.playSFX("UIHover");
                        onUIHowToPlay = true;
                    }
                    toggleHighlightHowToPlayButton(true);
                    Console.WriteLine("mouse on HowToPlay");

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        gameController.Instance.setPauseMenuState(gameController.pauseMenuStateType.kHowToPlay);
                        //Console.WriteLine("Options Pressed");
                    }
                }

                else
                {
                    toggleHighlightHowToPlayButton(false);
                    onUIHowToPlay = false;

                }


                #endregion

                #region Quit
                if (Utility.isAonB(mousePos, quitBtn.pos.position, quitTexSize.x, quitTexSize.y))
                {
                    if (!onUIQuit)
                    {
                        audioType.playSFX("UIHover");
                        onUIQuit = true;
                    }
                    toggleHighlightQuitButton(true);
                    //Console.WriteLine("mouse on Quit");

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {

                        //pauseMenuState = pauseMenuStateType.kOption;
                        Console.WriteLine("Quit Pressed");
                        sceneType.endSceneTransition("Stage_Select", transitionFunction, transEntity, dt, 0);
                        //sceneType.endSceneTransition("Opening_Cutscene", transitionFunction, transEntity, dt, 2.5);

                    }

                }
                else
                {
                    toggleHighlightQuitButton(false);
                    onUIQuit = false;
                }
                #endregion
            }
            #endregion
            #region Option State
            else if (gameController.Instance.getPauseMenuState() == gameController.pauseMenuStateType.kOption)
            {
                //unhow Pause Entity
                for (int i = 0; i < 5; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }
                for (int i = 34; i < 35; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                //show the options Entity
                for (int i = 5; i < 34; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }

                //unshow the howtoplay entity
                // 36 and 35
                
                for (int i = 35; i < 37; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                //Do option state input logic
                if (inputType.isKeyClicked(keycodeType.kESCAPE))
                {
                    gameController.Instance.setPauseMenuState(gameController.pauseMenuStateType.kPaused);
                    Console.WriteLine("Back to pause menu thru esc");
                }

                // mouse UI
                inputType.getCurMousePos(out vector2DType mousePos);
                getTextureSize(out vector2DType textureSize);

                // check if mouse is on back button
                if (Utility.isAonB(mousePos, backBtn.pos.position, backTexSize.x, backTexSize.y))
                {
                    if (!onUIBack)
                    {
                        audioType.playSFX("UIHover");
                        onUIBack = true;
                    }
                    toggleHighlightBackButton(true);
                    Console.WriteLine("mouse on Options");

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        gameController.Instance.setPauseMenuState(gameController.pauseMenuStateType.kPaused);
                        Console.WriteLine("back Pressed");
                        //backPressed = true;

                    }
                }
                else
                {
                    toggleHighlightBackButton(false);
                    onUIBack = false;
                }

                // music stuff
                // current music vol
                double currentVolume = audioType.getBGMVol();
                //Console.WriteLine($"Current BGM Volume: {currentVolume}");

                // music +
                if (Utility.isAonB(mousePos, musicPlusButton.pos.position, musicPlusTexSize.x, musicPlusTexSize.y))
                {
                    if (!musicOnUIPlus)
                    {
                        //audioType.playSFX("UIHover");
                        musicOnUIPlus = true;
                    }
                    musicToggleHighlightPlusButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        audioType.playSFX("UIHover");
                        audioType.setBGMVol(Math.Min(1.0, currentVolume + 0.1));
                        //Console.WriteLine($"New BGM Volume: {audioType.getBGMVol()}");

                        //toggleHighlightMusicBox(true);

                    }
                    else
                    {
                        //toggleHighlightMusicBox(false);
                    }
                }
                else
                {
                    musicToggleHighlightPlusButton(false);
                    musicOnUIPlus = false;
                }

                // music -
                if (Utility.isAonB(mousePos, musicMinusButton.pos.position, musicMinusTexSize.x, musicMinusTexSize.y))
                {
                    if (!musicOnUIMinus)
                    {
                        //audioType.playSFX("UIHover");
                        musicOnUIMinus = true;
                    }
                    musicToggleHighlightMinusButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        audioType.playSFX("UIHover");
                        audioType.setBGMVol(Math.Max(0.0, currentVolume - 0.1));
//                        Console.WriteLine($"New BGM Volume: {audioType.getBGMVol()}");

                        //toggleHighlightMusicBox(true);
                    }

                    //else { toggleHighlightMusicBox(false); }
                }
                else
                {
                    musicToggleHighlightMinusButton(false);
                    musicOnUIMinus = false;
                }

                // sfx stuff
                // current sfx
                double currentSFXVolume = audioType.getSFXVol();
                Console.WriteLine($"Current SFX Volume: {currentSFXVolume}");

                // sfx +
                if (Utility.isAonB(mousePos, sfxPlusButton.pos.position, sfxPlusTexSize.x, sfxPlusTexSize.y))
                {
                    if (!sfxOnUIPlus)
                    {
                        //audioType.playSFX("UIHover");
                        sfxOnUIPlus = true;
                    }
                    sfxToggleHighlightPlusButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        audioType.playSFX("UIHover");
                        audioType.setSFXVol(Math.Min(1.0, currentSFXVolume + 0.1));
                        //Console.WriteLine($"New SFX Volume: {audioType.getSFXVol()}");

                        //toggleHighlightSFXBox(true);
                    }
                    //else { toggleHighlightSFXBox(false); }
                }
                else
                {
                    sfxToggleHighlightPlusButton(false);
                    sfxOnUIPlus = false;
                }

                // sfx -
                if (Utility.isAonB(mousePos, sfxMinusButton.pos.position, sfxMinusTexSize.x, sfxMinusTexSize.y))
                {
                    if (!sfxOnUIMinus)
                    {
                        //audioType.playSFX("UIHover");
                        sfxOnUIMinus = true;
                    }
                    sfxToggleHighlightMinusButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        audioType.playSFX("UIHover");
                        //internalCall.getSFXVol();

                        audioType.setSFXVol(Math.Max(0.0, currentSFXVolume - 0.1));
                        //Console.WriteLine($"New SFX Volume: {audioType.getSFXVol()}");

                        //toggleHighlightSFXBox(true);
                    }
                    //else { toggleHighlightSFXBox(false); }
                }
                else
                {
                    sfxToggleHighlightMinusButton(false);
                    sfxOnUIMinus = false;
                }

                for (int i = 0; i < 10; ++i)
                {
                    textureComponentType tileTex = bgmEntity[i].getComponent<textureComponentType>();
                    textureType newTex = tileTex.texture;
                    newTex.textureName = i < (int)(currentVolume * 10) ? "volHighlighted" : "volDefault";
                    tileTex.texture = newTex;

                    tileTex = sfxEntity[i].getComponent<textureComponentType>();
                    newTex = tileTex.texture;
                    newTex.textureName = i < (int)(currentSFXVolume * 10) ? "volHighlighted" : "volDefault";
                    tileTex.texture = newTex;
                }

            }
            #endregion

            #region How To Play State
            else if (gameController.Instance.getPauseMenuState() == gameController.pauseMenuStateType.kHowToPlay)
            {
                //unshow Pause Entity
                for (int i = 0; i < 5; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }
                for (int i = 34; i < 35; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                //unshow the options Entity
                for (int i = 5; i < 34; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }

                //show the howtoplay entity
                // 36 and 35
                
                for (int i = 35; i < 37; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }

                //Do how to pplay state input logic
                if (inputType.isKeyClicked(keycodeType.kESCAPE))
                {
                    gameController.Instance.setPauseMenuState(gameController.pauseMenuStateType.kPaused);
                    //Console.WriteLine("Back to pause menu thru esc");
                }

                // mouse UI
                inputType.getCurMousePos(out vector2DType mousePos);
                getTextureSize(out vector2DType textureSize);

                // check if mouse is on back button
                if (Utility.isAonB(mousePos, back2Btn.pos.position, back2TexSize.x, back2TexSize.y))
                {
                    if (!onUIBack2)
                    {
                        audioType.playSFX("UIHover");
                        onUIBack2 = true;
                    }
                    toggleHighlightBack2Button(true);
                    

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        gameController.Instance.setPauseMenuState(gameController.pauseMenuStateType.kPaused);
                        
                    }
                }
                else
                {
                    toggleHighlightBack2Button(false);
                    onUIBack2 = false;
                }


            }
            #endregion

        } // end update

        void transitionFunction(entityType[] entities, double accumulatedTime, 
            double transitionTime) {}

        void toggleHighlightResumeButton(bool isHighlight)
        {
            textureComponentType tileTex = resumeBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "ResumeGameHighlighted" : "ResumeGameDefault";
            tileTex.texture = newTex;
        }

        void toggleHighlightOptionsButton(bool isHighlight)
        {
            textureComponentType tileTex = optionsBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "OptionsHighlighted" : "Text_Options";
            tileTex.texture = newTex;
        }

        void toggleHighlightQuitButton(bool isHighlight)
        {
            textureComponentType tileTex = quitBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "QuitHighlighted" : "Text_Quit ToLevelSelect";
            tileTex.texture = newTex;
        }

        void toggleHighlightBackButton(bool isHighlight)
        {
            textureComponentType tileTex = backBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "BackButtonHighlighted" : "BackButtonDefault";
            tileTex.texture = newTex;
        }

        void toggleHighlightBack2Button(bool isHighlight)
        {
            textureComponentType tileTex = back2Btn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "BackButtonHighlighted" : "BackButtonDefault";
            tileTex.texture = newTex;
        }
        void musicToggleHighlightPlusButton(bool isHighlight)
        {
            textureComponentType tileTex = musicPlusButton.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "PlusDefault" : "PlusDefault";
            tileTex.texture = newTex;
        }

        void musicToggleHighlightMinusButton(bool isHighlight)
        {
            textureComponentType tileTex = musicMinusButton.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "MinusDefault" : "MinusDefault";
            tileTex.texture = newTex;

        }
        void sfxToggleHighlightPlusButton(bool isHighlight)
        {
            textureComponentType tileTex = musicPlusButton.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "sfxPlusDefault" : "sfxPlusDefault";
            tileTex.texture = newTex;
        }

        void sfxToggleHighlightMinusButton(bool isHighlight)
        {
            textureComponentType tileTex = musicMinusButton.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "sfxMinusDefault" : "sfxMinusDefault";
            tileTex.texture = newTex;

        }

        void toggleHighlightHowToPlayButton(bool isHighlight)
        {
            //Console.WriteLine("12345676543234565432345");
            textureComponentType tileTex = howToPlayBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "HowtoPlayHover" : "HowToPlayBtn";
            tileTex.texture = newTex;
        }
    }
}
