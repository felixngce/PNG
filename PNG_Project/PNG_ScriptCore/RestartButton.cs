/* Start Header
*****************************************************************/
/*!
\file   RestartButton.cs
\author Gan Kah Loke, g.kahloke, 2303193

\par	g.kahloke@digipen.edu

\date Mar 10, 2025
\brief this is cs for the restart button

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static System.TimeZoneInfo;

namespace png
{
    public class RestartButton : entityType
    {
        private entityType[] glowEntity = null;
        private positionComponentType restartBtnPos;

        private bool onUI = false;
        private bool increasing = true; // Track direction of fade
        private double glowTimer = 0f; // Time tracker
        private double glowDuration = 0.5; // How fast the glow flickers between states

        void onCreate()
        {
            getReferencedEntities(ref glowEntity);
            restartBtnPos = getComponent<positionComponentType>();

            // Start the glow transparent
            colorComponentType colorClass = glowEntity[0].getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 0;
            colorClass.color = color;
        }

        void onUpdate(double dt)
        {
            //At pause state, cant press restart
            if (gameController.Instance.getPauseMenuState() != gameController.pauseMenuStateType.kPlaying) return;

            //At tutorial, no restart
            if (sceneType.getCurrentScene() == "Game_Tutorial-1") return ;

            // at option, cant press restart
            //if (OptionsCOntroller.instance.getOptionsState() != OptionsCOntroller.optionsStateType.kPause) return;

            if (gameController.Instance.getRestartBtnGlow())
            {
                colorComponentType colorClass = glowEntity[0].getComponent<colorComponentType>();
                colorType color = colorClass.color;

                // Increase or decrease the glowTimer
                if (increasing)
                {
                    glowTimer += dt / glowDuration; // Increase over time
                    if (glowTimer >= 1f)
                    {
                        glowTimer = 1f;
                        increasing = false; // Start decreasing
                    }
                }
                else
                {
                    glowTimer -= dt / glowDuration; // Decrease over time
                    if (glowTimer <= 0f)
                    {
                        glowTimer = 0f;
                        increasing = true; // Start increasing again
                    }
                }

                color.a = (float)glowTimer; // Set alpha between 0 and 1
                colorClass.color = color;
            }
            else
            {
                colorComponentType colorClass = glowEntity[0].getComponent<colorComponentType>();
                colorType color = colorClass.color;
                color.a = 0;
                colorClass.color = color;
            }

            //Check for clicking of restart button
            inputType.getCurMousePos(out vector2DType mousePos);
            getTextureSize(out vector2DType textureSize);
            if (!gameController.Instance.getIsChecking() && Utility.isAonB(mousePos, restartBtnPos.pos, textureSize.x, textureSize.y))
            {
                if (!onUI)
                {
                    audioType.playSFX("UIHover");
                    onUI = true;
                }

                ToggleRestartHighlight(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    audioType.playSFX("Restart");
                    gameController.Instance.setLevelRestarting(true);
                }
            }
            else
            {
                ToggleRestartHighlight(false);
                onUI = false;
            }
        }

        public void GlowAlert()
        {
            gameController.Instance.setRestartBtnGlow(true);
        }

        public void ToggleRestartHighlight(bool isHighlight)
        {
            textureComponentType tileTex = getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Restart_Button_Glow" : "Reset_Button";
            tileTex.texture = newTex;
        }
    }
}
