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
        entityType[] refEntity = null;

        private bool isPaused = false;
        private bool onUIResume = false;
        private bool onUIOptions = false;
        private bool onUIQuit = false;

        private positionComponentType resumeBtn;
        private positionComponentType optionsBtn;
        private positionComponentType quitBtn;

        void onCreate()
        {
            // Get the UI button positions
            getReferencedEntities(ref refEntity);
            // 21, 19, 20
            resumeBtn = refEntity[0].getComponent<positionComponentType>();
            optionsBtn = refEntity[1].getComponent<positionComponentType>();
            quitBtn = refEntity[2].getComponent<positionComponentType>();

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
            // if escape press then pause menu
            if (inputType.isKeyPressed(keycodeType.kESCAPE))
            {
                Console.WriteLine("escape is pressed");
                isPaused = !isPaused;

                for (int i = 0; i < refEntity.Count(); i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }

            }
            
            // mouse UI
            inputType.getCurMousePos(out vector2DType mousePos);
            //Console.WriteLine($"Mouse Pos: {mousePos.x}, {mousePos.y}");

            getTextureSize(out vector2DType textureSize);
            Console.WriteLine($"Texture Size: {textureSize.x}, {textureSize.y}");


            // resume
            if (Utility.isAonB(mousePos, resumeBtn.pos, textureSize.x, textureSize.y))
            {
                if (!onUIResume)
                {
                    audioType.playSFX("UIHover");
                    onUIResume = true;
                }
                toggleHighlightResumeButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");
                    
                }
            }
            else
            {
                toggleHighlightResumeButton(false);
                onUIResume = false;
            }

            // options
            if (Utility.isAonB(mousePos, optionsBtn.pos, textureSize.x, textureSize.y))
            {
                if (!onUIOptions)
                {
                    audioType.playSFX("UIHover");
                    onUIOptions = true;
                }
                toggleHighlightOptionsButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");

                }
            }
            else
            {
                toggleHighlightOptionsButton(false);
                onUIOptions = false;
            }

            // quit
            if (Utility.isAonB(mousePos, quitBtn.pos, textureSize.x, textureSize.y))
            {
                if (!onUIQuit)
                {
                    audioType.playSFX("UIHover");
                    onUIQuit = true;
                }
                toggleHighlightQuitButton(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("StartGame");

                }
            }
            else
            {
                toggleHighlightQuitButton(false);
                onUIQuit = false;
            }

            

        } // end update

        
        void toggleHighlightResumeButton(bool isHighlight)
        {
            textureComponentType tileTex = resumeBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            //newTex.textureName = isHighlight ? "ResumeGameHighlighted" : "cantsee";
            tileTex.texture = newTex;
        }

        void toggleHighlightOptionsButton(bool isHighlight)
        {
            textureComponentType tileTex = optionsBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            //newTex.textureName = isHighlight ? "OptionsHighlighted" : "OptionDefault";
            tileTex.texture = newTex;
        }

        void toggleHighlightQuitButton(bool isHighlight)
        {
            textureComponentType tileTex = quitBtn.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            //newTex.textureName = isHighlight ? "QuitHighlighted" : "QuitDefault";
            tileTex.texture = newTex;
        }


    }
   
}
