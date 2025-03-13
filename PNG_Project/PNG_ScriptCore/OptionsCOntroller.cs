using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static png.PauseMenuController;

namespace png
{
    internal class OptionsCOntroller : entityType
    {
        public static OptionsCOntroller instance;
        //public static bool backPressed = false;

        public enum optionsStateType
        {
            kPause,
            kOptions,
        }

        // 3: background
        // 0: music
        // 2: sfx
        // 1: back
        // 4: music plus
        // 5: sfx plus
        // 6: music minus
        // 7: sfx minus
        entityType[] refEntity = null;

        private optionsStateType optionsState = optionsStateType.kPause;
        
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

        void onCreate()
        {
            instance = this;

            // back button
            getReferencedEntities(ref refEntity);
            backBtn = refEntity[1].getComponent<positionComponentType>();

            refEntity[1].getTextureSize(out backTexSize);

            // Assign the + and - buttons for music
            musicPlusButton = refEntity[4].getComponent<positionComponentType>();
            musicMinusButton = refEntity[6].getComponent<positionComponentType>();

            refEntity[4].getTextureSize(out musicPlusTexSize);
            refEntity[6].getTextureSize(out musicMinusTexSize);

            // Assign the + and - buttons for sfx
            sfxPlusButton = refEntity[5].getComponent<positionComponentType>();
            sfxMinusButton = refEntity[7].getComponent<positionComponentType>();

            refEntity[5].getTextureSize(out sfxPlusTexSize);
            refEntity[7].getTextureSize(out sfxMinusTexSize);

            // alpha = 0 for the options menu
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
            if (optionsState == optionsStateType.kPause)
            {
                // disable options entity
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
                    optionsState = optionsStateType.kOptions;
                    Console.WriteLine("Change to pause State");
                }

                
            }

            else if (optionsState == optionsStateType.kOptions)
            {
                // show options entity
                for (int i = 0; i < refEntity.Count(); i++)
                {

                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }

                if (inputType.isKeyClicked(keycodeType.kESCAPE))
                {
                    // Switch back to pause menu instead of returning to game
                    optionsState = optionsStateType.kPause;

                    // Disable options UI and reset state


                    // Reset backPressed flag
                    //backPressed = true;

                    Console.WriteLine("Back to Pause Menu");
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
                        optionsState = optionsStateType.kPause;
                        Console.WriteLine("back Pressed");
                        //backPressed = true;

                    }
                }
                else
                {
                    toggleHighlightBackButton(false);
                    onUIBack = false;
                }

               

                


                /*// music stuff
                // current music vol
                double currentVolume = audioType.getBGMVol();
                Console.WriteLine($"Current BGM Volume: {currentVolume}");

                // music +
                if (Utility.isAonB(mousePos, musicPlusButton.pos, musicPlusTexSize.x, musicPlusTexSize.y))
                {
                    if (!musicOnUIPlus)
                    {
                        audioType.playSFX("UIHover");
                        musicOnUIPlus = true;
                    }
                    toggleHighlightPlusButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        

                        // increase music
                        double newVolume = Math.Min(1.0, currentVolume + 0.1);
                        audioType.setBGMVol(newVolume);
                        Console.WriteLine($"New BGM Volume: {newVolume}");


                    }
                }
                else
                {
                    toggleHighlightPlusButton(false);
                    musicOnUIPlus = false;
                }

                // music -
                if (Utility.isAonB(mousePos, musicMinusButton.pos, musicMinusTexSize.x, musicMinusTexSize.y))
                {
                    if (!musicOnUIMinus)
                    {
                        audioType.playSFX("UIHover");
                        musicOnUIMinus = true;
                    }
                    toggleHighlightMinusButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        //internalCall.getBGMVol();

                        // decrease music
                        double newVolume = Math.Max(0.0, currentVolume - 0.1);
                        audioType.setBGMVol(newVolume);
                        Console.WriteLine($"New BGM Volume: {newVolume}");
                    }
                }
                else
                {
                    toggleHighlightMinusButton(false);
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
                        audioType.playSFX("UIHover");
                        sfxOnUIPlus = true;
                    }
                    toggleHighlightPlusButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        //internalCall.getSFXVol();
                        double newSFXVolume = Math.Min(1.0, currentSFXVolume + 0.1);
                        audioType.setBGMVol(newSFXVolume);
                        Console.WriteLine($"New SFX Volume: {newSFXVolume}");
                    }
                }
                else
                {
                    toggleHighlightPlusButton(false);
                    sfxOnUIPlus = false;
                }

                // sfx -
                if (Utility.isAonB(mousePos, sfxMinusButton.pos, sfxMinusTexSize.x, sfxMinusTexSize.y))
                {
                    if (!sfxOnUIMinus)
                    {
                        audioType.playSFX("UIHover");
                        sfxOnUIMinus = true;
                    }
                    toggleHighlightMinusButton(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        //internalCall.getSFXVol();

                        double newSFXVolume = Math.Max(0.0, currentSFXVolume - 0.1);
                        audioType.setSFXVol(newSFXVolume);
                        Console.WriteLine($"New SFX Volume: {newSFXVolume}");
                    }
                }
                else
                {
                    toggleHighlightMinusButton(false);
                    sfxOnUIMinus = false;
                }*/

            }
            

        } // end update

        void toggleHighlightBackButton(bool isHighlight)
        {
            textureComponentType tileTex = backBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "BackButtonHighlighted" : "BackButtonDefault";
            tileTex.texture = newTex;
        }
        void toggleHighlightPlusButton(bool isHighlight)
        {
            textureComponentType tileTex = musicPlusButton.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "PlusDefault" : "PlusDefault";
            tileTex.texture = newTex;
        }

        void toggleHighlightMinusButton(bool isHighlight)
        {
            textureComponentType tileTex = musicMinusButton.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "MinusDefault" : "MinusDefault";
            tileTex.texture = newTex;

        }
    }
}
