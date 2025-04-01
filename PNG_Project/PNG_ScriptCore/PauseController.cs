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
//using static png.OptionsCOntroller;
using static System.TimeZoneInfo;

namespace png
{
    internal class PauseMenuController : entityType
    {
        entityType[] transEntity = null;
        //public static bool optionsPressed = false;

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

        entityType[] refEntity = null;
        entityType[] bgmEntity = null;
        entityType[] sfxEntity = null;

        private bool onUIResume = false;
        private bool onUIOptions = false;
        private bool onUIQuit = false;

        private positionComponentType resumeBtn;
        private vector2DType resumeTexSize;

        private positionComponentType optionsBtn;
        private vector2DType optionTexSize;

        private positionComponentType quitBtn;
        private vector2DType quitTexSize;

        // for back button
        private bool onUIBack = false;
        private positionComponentType backBtn;
        private vector2DType backTexSize;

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

        // music and sfx box
        //private positionComponentType musicBox = null;
        //private positionComponentType sfxBox;
        //private vector2DType musicBoxTexSize;
        //private vector2DType sfxBoxTexSize;
       // private bool onUImusicBox = false;
       // private bool onUIsfxBox = false;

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

            refEntity[2].getTextureSize(out resumeTexSize);
            refEntity[3].getTextureSize(out optionTexSize);
            refEntity[4].getTextureSize(out quitTexSize);

            // back button
            
            backBtn = refEntity[13].getComponent<positionComponentType>();

            refEntity[13].getTextureSize(out backTexSize);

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
                //unshow the options Entity
                for (int i = 5; i < refEntity.Count(); i++)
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
                if (Utility.isAonB(mousePos, resumeBtn.pos, resumeTexSize.x, resumeTexSize.y))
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
                if (Utility.isAonB(mousePos, optionsBtn.pos, optionTexSize.x, optionTexSize.y))
                {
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
                        Console.WriteLine("Options Pressed");
                        //optionsPressed = true;

                    }
                }
                
                else
                {
                    toggleHighlightOptionsButton(false);
                    onUIOptions = false;
                    
                }
                #endregion

                #region Quit
                if (Utility.isAonB(mousePos, quitBtn.pos, quitTexSize.x, quitTexSize.y))
                {
                    if (!onUIQuit)
                    {
                        audioType.playSFX("UIHover");
                        onUIQuit = true;
                    }
                    toggleHighlightQuitButton(true);
                    Console.WriteLine("mouse on Quit");

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        //pauseMenuState = pauseMenuStateType.kOption;
                        Console.WriteLine("Quit Pressed");
                        sceneType.endSceneTransition("Stage_Select", transitionFunction, transEntity, dt, 0);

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
                //Show Whatever button at options
                for (int i = 0; i < 5; i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 0;
                    colorClass.color = color;
                }
                for (int i = 6; i < refEntity.Count(); i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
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
                if (Utility.isAonB(mousePos, backBtn.pos, backTexSize.x, backTexSize.y))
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
                if (Utility.isAonB(mousePos, musicPlusButton.pos, musicPlusTexSize.x, musicPlusTexSize.y))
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


                        // increase music
                        /*double newVolume = Math.Min(1.0, currentVolume + 0.1);
                        audioType.setBGMVol(newVolume);*/
                        //Console.WriteLine($"New BGM Volume: {newVolume}");

                        audioType.setBGMVol(Math.Min(1.0, currentVolume + 0.1));
                        //Console.WriteLine($"New BGM Volume: {audioType.getBGMVol()}");

                        //toggleHighlightMusicBox(true);

                    }
                    else {
                        //toggleHighlightMusicBox(false);
                    }
                }
                else
                {
                    musicToggleHighlightPlusButton(false);
                    musicOnUIPlus = false;
                }

                // music -
                if (Utility.isAonB(mousePos, musicMinusButton.pos, musicMinusTexSize.x, musicMinusTexSize.y))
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
                        //internalCall.getBGMVol();

                        // decrease music
                        /*double newVolume = Math.Max(0.0, currentVolume - 0.1);
                        audioType.setBGMVol(newVolume);
                        Console.WriteLine($"New BGM Volume: {newVolume}");*/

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
                if (Utility.isAonB(mousePos, sfxPlusButton.pos, sfxPlusTexSize.x, sfxPlusTexSize.y))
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
                        //internalCall.getSFXVol();
                        /*double newSFXVolume = Math.Min(1.0, currentSFXVolume + 0.1);
                        audioType.setSFXVol(newSFXVolume);
                        Console.WriteLine($"New SFX Volume: {newSFXVolume}");*/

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
                if (Utility.isAonB(mousePos, sfxMinusButton.pos, sfxMinusTexSize.x, sfxMinusTexSize.y))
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

                        /*double newSFXVolume = Math.Max(0.0, currentSFXVolume - 0.1);
                        audioType.setSFXVol(newSFXVolume);
                        Console.WriteLine($"New SFX Volume: {newSFXVolume}");*/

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
                    newTex.textureName = i < (currentVolume * 10) ? "volHighlighted" : "volDefault";
                    tileTex.texture = newTex;

                    tileTex = sfxEntity[i].getComponent<textureComponentType>();
                    newTex = tileTex.texture;
                    newTex.textureName = i < (currentSFXVolume * 10) ? "volHighlighted" : "volDefault";
                    tileTex.texture = newTex;
                }

            }
            #endregion

           

        } // end update

        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            /*#region Visual Transition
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
            #endregion*/
        }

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
        //void toggleHighlightMusicBox(bool isHighlight)
        //{
        //    //textureComponentType tileTex = musicBox.entity.getComponent<textureComponentType>();
        //    //textureType newTex = tileTex.texture;
        //    //newTex.textureName = isHighlight ? "volHighlighted" : "volDefault";
        //    //tileTex.texture = newTex;

        //}

        //void toggleHighlightSFXBox(bool isHighlight)
        //{
        //    //textureComponentType tileTex = sfxBox.entity.getComponent<textureComponentType>();
        //    //textureType newTex = tileTex.texture;
        //    //newTex.textureName = isHighlight ? "volHighlighted" : `"volDefault";
        //    //tileTex.texture = newTex;

        //}

    }
   
}
