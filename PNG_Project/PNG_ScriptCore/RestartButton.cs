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
        private entityType[] refEntities = null;
        private entityType glowEntity = null; // 0
        private entityType encouragementTxtEntity = null; // 1
        private positionComponentType restartBtnPos;

        private bool onUI = false;
        private bool isIncreasing = true; // Track direction of fade
        private bool isRevealing = false;
        private double glowTimer = 0f; // Time tracker
        private double glowDuration = 0.5; // How fast the glow flickers between states
        private double revealTimer = 0f; // Time tracker for encouragement text show
        private double revealDuration = 0.5; // How fast the encouragement text appears

        void onCreate()
        {
            getReferencedEntities(ref refEntities);
            glowEntity = refEntities[0];
            encouragementTxtEntity = refEntities[1];

            restartBtnPos = getComponent<positionComponentType>();

            // Start the glow transparent
            colorComponentType colorClass = glowEntity.getComponent<colorComponentType>();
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
                colorComponentType colorClass = glowEntity.getComponent<colorComponentType>();
                colorType color = colorClass.color;

                // Increase or decrease the glowTimer
                if (isIncreasing)
                {
                    glowTimer += dt / glowDuration; // Increase over time
                    if (glowTimer >= 1f)
                    {
                        glowTimer = 1f;
                        isIncreasing = false; // Start decreasing
                    }
                }
                else
                {
                    glowTimer -= dt / glowDuration; // Decrease over time
                    if (glowTimer <= 0f)
                    {
                        glowTimer = 0f;
                        isIncreasing = true; // Start increasing again
                    }
                }

                color.a = (float)glowTimer; // Set alpha between 0 and 1
                colorClass.color = color;
            }
            else
            {
                colorComponentType colorClass = glowEntity.getComponent<colorComponentType>();
                colorType color = colorClass.color;
                color.a = 0;
                colorClass.color = color;
            }

            // Encouragement text
            isRevealing = gameController.Instance.getShowEncouragement();

            if (!isRevealing)
            {
                HideEncouragementText();
                revealTimer = 0.0;
                isRevealing = true;
            }

            if (gameController.Instance.getShowEncouragement())
            {
                RevealEncouragementText(dt);
            }
            else
            {
                HideEncouragementText();

                textureComponentType encouragementTex = encouragementTxtEntity.getComponent<textureComponentType>();
                textureType tex = GetRandomEncouragementTex();
                encouragementTex.texture = tex;
            }

            //Check for clicking of restart button
            inputType.getCurMousePos(out vector2DType mousePos);
            getTextureSize(out vector2DType textureSize);
            if (!gameController.Instance.getIsChecking() && Utility.isAonB(mousePos, restartBtnPos.pos.position, textureSize.x, textureSize.y))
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

        public void ToggleRestartHighlight(bool isHighlight)
        {
            textureComponentType tileTex = getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Restart_Button_Glow" : "Reset_Button";
            tileTex.texture = newTex;
        }

        private System.Random rng = new System.Random();

        private textureType GetRandomEncouragementTex()
        {
            int rand = rng.Next(1, 11); // 1 to 10 inclusive
            textureType tex = new textureType
            {
                textureName = $"Encouragement{rand}"
            };
            return tex;
        }

        private void RevealEncouragementText(double dt)
        {
            colorComponentType colorClass = encouragementTxtEntity.getComponent<colorComponentType>();
            colorType color = colorClass.color;
            revealTimer += dt / revealDuration; // Increase over time
            if (revealTimer >= 1f)
            {
                revealTimer = 1f;
            }
            color.a = (float)revealTimer; // Set alpha between 0 and 1
            colorClass.color = color;
        }

        private void HideEncouragementText()
        {
            colorComponentType colorClass = encouragementTxtEntity.getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 0;
            colorClass.color = color;
        }
    }
}
