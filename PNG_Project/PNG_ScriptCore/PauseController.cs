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
        public static PauseMenuController instance;
        public static bool optionsPressed = false;

        //0: background
        //1: Pause Text
        //2: Resume Game
        //3: Options
        //4: Quit
        //5: Arrow
        entityType[] refEntity = null;

        public enum pauseMenuStateType
        {
            kPlaying,
            kPaused,
            kOption,
        }

        private pauseMenuStateType pauseMenuState = pauseMenuStateType.kPlaying;

        private bool onUIResume = false;
        private bool onUIOptions = false;
        private bool onUIQuit = false;

        private positionComponentType resumeBtn;
        private vector2DType resumeTexSize;

        private positionComponentType optionsBtn;
        private vector2DType optionTexSize;

        private positionComponentType quitBtn;
        private vector2DType quitTexSize;

        

        void onCreate()
        {
            instance = this;

            // Get the UI button positions
            getReferencedEntities(ref refEntity);

            resumeBtn = refEntity[2].getComponent<positionComponentType>();
            optionsBtn = refEntity[3].getComponent<positionComponentType>();
            quitBtn = refEntity[4].getComponent<positionComponentType>();

            refEntity[2].getTextureSize(out resumeTexSize);
            refEntity[3].getTextureSize(out optionTexSize);
            refEntity[4].getTextureSize(out quitTexSize);

            for (int i = 0; i < refEntity.Count(); i++)
            {
                colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                colorType color = colorClass.color;
                color.a = 0;
                colorClass.color = color;
            }

        }

        void onUpdate(double dt)
        {
            #region Playing State
            if (pauseMenuState == pauseMenuStateType.kPlaying)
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
                    pauseMenuState = pauseMenuStateType.kPaused;
                    Console.WriteLine("Change to pause State");
                }
            }
            #endregion
            #region Pause State
            else if (pauseMenuState == pauseMenuStateType.kPaused)
            {
                //Show Pause Entity
                for (int i = 0; i < refEntity.Count(); i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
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
                        pauseMenuState = pauseMenuStateType.kPlaying;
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
                    pauseMenuState = pauseMenuStateType.kPlaying;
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
                        pauseMenuState = pauseMenuStateType.kOption;
                        Console.WriteLine("Options Pressed");
                        optionsPressed = true;

                    }
                    //optionsPressed = false;
                    if (optionsPressed)
                    {
                        // if option pressed, unsee this pause menu
                        for (int i = 0; i < refEntity.Count(); i++)
                        {
                            colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                            colorType color = colorClass.color;
                            color.a = 0;
                            colorClass.color = color;
                        }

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
                        pauseMenuState = pauseMenuStateType.kOption;
                        Console.WriteLine("Quit Pressed");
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
            else
            {
                //Show Whatever button at options 

                //Do option state input logic
                if (inputType.isKeyClicked(keycodeType.kESCAPE))
                {
                    pauseMenuState = pauseMenuStateType.kPaused;
                    Console.WriteLine("Back to pause menu thru esc");
                }
            }
            #endregion

            if (OptionsCOntroller.backPressed)
            {
                pauseMenuState = pauseMenuStateType.kPaused;

                onUIResume = false;
                onUIOptions = false;
                onUIQuit = false;

                OptionsCOntroller.backPressed = false;

            }

        } // end update

        public pauseMenuStateType getPauseMenuState()
        {
            return pauseMenuState;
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

    }
   
}
