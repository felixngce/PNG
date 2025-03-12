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
        public static bool backPressed = false;

        public enum optionsStateType
        {
            kPause,
            kOptions,
        }

        // 3: background
        // 0: music
        // 2: sfx
        // 1: back
        entityType[] refEntity = null;

        private optionsStateType optionsState = optionsStateType.kPause;
        
        private bool onUIBack = false;

        private positionComponentType backBtn;
        private vector2DType backTexSize;
       

        void onCreate()
        {
            instance = this;

            getReferencedEntities(ref refEntity);
            backBtn = refEntity[1].getComponent<positionComponentType>();

            refEntity[1].getTextureSize(out backTexSize);

           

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

                // if optionsPressed during the pausemenu state
                if (PauseMenuController.optionsPressed)
                {
                    optionsState = optionsStateType.kOptions;
                    Console.WriteLine("Change to options State");
                }
                PauseMenuController.optionsPressed = false;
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
                // mouse UI
                inputType.getCurMousePos(out vector2DType mousePos);
                getTextureSize(out vector2DType textureSize);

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
                        backPressed = true;

                    }
                }
                else
                {
                    toggleHighlightBackButton(false);
                    onUIBack = false;

                }

                if (PauseMenuController.optionsPressed)
                {
                    optionsState = optionsStateType.kOptions;
                    //backPressed = false;
                    PauseMenuController.optionsPressed = false;
                }

            }

        } // end update

        /*public optionsStateType getOptionsState()
        {
            return optionsState;
        }*/

        void toggleHighlightBackButton(bool isHighlight)
        {
            textureComponentType tileTex = backBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "BackButtonHighlighted" : "BackButtonDefault";
            tileTex.texture = newTex;
        }
    }

}

