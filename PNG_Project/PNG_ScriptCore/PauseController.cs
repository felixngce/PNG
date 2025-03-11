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

        /*public void addPauseMenuBackground(bool isPaused)
        {
            textureComponentType pauseBGTex = getComponent<textureComponentType>();
            textureType newTex = pauseBGTex.texture;

            // Change to an image when highlight is ON
            newTex.textureName = isPaused ? "PauseMenu_Background" : "null";

            pauseBGTex.texture = newTex;

        }*/

        void onUpdate(double dt)
        {
            // Toggle Pause Menu when ESC is pressed
            //mouseEvent->isKeyPressed(GLFW_KEY_0)



            // return this line of logic code
            //if (inputType.isKeyPressed(keycodeType.kESCAPE))
            //{
            //    isPaused = !isPaused;
            //    togglePauseState(isPaused);
            //}

            //if (!isPaused) return;
            if (inputType.isKeyPressed(keycodeType.kESCAPE))
            {
                Console.WriteLine("escape is pressed");

                for (int i = 0; i < refEntity.Count(); i++)
                {
                    colorComponentType colorClass = refEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }

            }




            //inputType.getCurMousePos(out vector2DType mousePos);
            //getTextureSize(out vector2DType textureSize);

            //// Resume Game Button
            //if (Utility.isAonB(mousePos, resumeBtn.pos, textureSize.x, textureSize.y))
            //{
            //    if (!onUIResume)
            //    {
            //        audioType.playSFX("UIHover");
            //        onUIResume = true;
            //    }
            //    toggleHighlightButton(resumeBtn, true);

            //    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
            //    {
            //        audioType.playSFX("ResumeGame");
            //        isPaused = false;
            //        togglePauseState(false);
            //    }
            //}
            //else
            //{
            //    toggleHighlightButton(resumeBtn, false);
            //    onUIResume = false;
            //}

            //// Options Button
            //if (Utility.isAonB(mousePos, optionsBtn.pos, textureSize.x, textureSize.y))
            //{
            //    if (!onUIOptions)
            //    {
            //        audioType.playSFX("UIHover");
            //        onUIOptions = true;
            //    }
            //    toggleHighlightButton(optionsBtn, true);

            //    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
            //    {
            //        audioType.playSFX("OpenOptions");
            //        openOptionsMenu();
            //    }
            //}
            //else
            //{
            //    toggleHighlightButton(optionsBtn, false);
            //    onUIOptions = false;
            //}

            //// Quit to Level Select Button
            //if (Utility.isAonB(mousePos, quitBtn.pos, textureSize.x, textureSize.y))
            //{
            //    if (!onUIQuit)
            //    {
            //        audioType.playSFX("UIHover");
            //        onUIQuit = true;
            //    }
            //    toggleHighlightButton(quitBtn, true);

            //    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
            //    {
            //        audioType.playSFX("QuitToMenu");
            //        //sceneType.loadScene("LevelSelect");
            //    }
            //}
            //else
            //{
            //    toggleHighlightButton(quitBtn, false);
            //    onUIQuit = false;
            //}
        }

        void togglePauseState(bool paused)
        {
            // Pause or resume the game logic
            if (paused)
            {
                //gameEngine.freezeGame(true); // Freezes gameplay
                audioType.setBGMVol(0.5); // Lower BGM volume
            }
            else
            {
                //gameengine.freezeGame(false); // Resumes gameplay
                audioType.setBGMVol(1.0); // Restore BGM volume
            }
        }

        void toggleHighlightButton(positionComponentType button, bool highlight)
        {
            textureComponentType tileTex = button.entity.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = highlight ? "Button_Highlight" : "Button_Default";
            tileTex.texture = newTex;
        }

        void openOptionsMenu()
        {
            // Placeholder: Open an options menu
            //sceneType.loadScene("OptionsMenu");
        }

    }
    /*internal class PauseController
    {
    }*/
}
