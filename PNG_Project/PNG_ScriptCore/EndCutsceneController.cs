/* Start Header
*****************************************************************/
/*!
\file   EndCutsceneController.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs to control cut scene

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

namespace png
{
    internal class EndCutsceneController : entityType
    {
        entityType[] entities;
        entityType skipBtn;
        entityType tintEntity = null;

        positionComponentType skipBtnPos;
        positionComponentType cutscenePos;
        //vector2DType currentPos;

        bool isNextCutscene = false;
        int finalIndex = 5;
        int activeIndex = 4;
        //private float targetX;
        //private float xInterval = 1920f;
        //private float slideSpeed = 640f; // Speed of sliding to the left

        //private float delayTime = 1f;
        //private double elapsedTime = 0f;
        //private bool isDelayTransition = false;
        //private bool initTransition = false;
        private bool entering = true;
        private bool fading = false;
        private bool isInteractable = false;

        void onCreate()
        {
            getReferencedEntities(ref entities);
            skipBtn = entities[0];
            skipBtnPos = skipBtn.getComponent<positionComponentType>();

            // Hide next button first
            SetButtonInteraction(false);

            // Fade in default
            tintEntity = entities[1];
            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 1;
            colorClass.color = color;

            cutscenePos = getComponent<positionComponentType>();
            //currentPos = cutscenePos.pos;

            SetCutsceneTexture(activeIndex);

            //Play BGM
            audioType.playBGM("AirStageBGM"); // cutscene bgm?
            audioType.setBGMVol(audioType.getBGMVol());
        }

        void onUpdate(double dt)
        {
            //Activate onEnter Transition
            #region onEnter Transition
            if (entering)
            {
                // Fade in
                FadeIn(dt);
            }
            #endregion

            if (fading)
            {
                // Fade out
                FadeOut(dt);
            }

            // Handle button clicks
            internalCall.getSceneMousePosition(out vector2DType mousePos);
            internalCall.getTextureSize(skipBtn.entityID, out vector2DType texSize);

            if (!isInteractable || skipBtnPos == null) return;

            if (inputType.isKeyClicked(keycodeType.kS))
            {
                entering = false;
                fading = true;
                isInteractable = false;
                sceneType.endSceneTransition("Stage_Select_Aquarius", transitionFunction, entities, dt, 2);
                activeIndex = 5;

                return;
            }

            // Check if mouse is on the "skip button" and not anywhere else
            if (Utility.isAonB(mousePos, skipBtnPos.pos.position, texSize.x, texSize.y))
            {
                ToggleSkipTexture(true);

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    // Play SFX
                    audioType.playSFX("UIHover");
                }

                if (inputType.isMousePressed(mouse.kMOUSE_BUTTON_LEFT) && !isNextCutscene)
                {
                    //Console.WriteLine("Skipping cutscene and going to Stage_Select...");

                    // cutscene logic put false
                    entering = false;
                    fading = true;
                    isInteractable = false;

                    // Stop background music immediately
                    //audioType.stopBGM();

                    // Load stageselect 
                    sceneType.endSceneTransition("Stage_Select_Aquarius", transitionFunction, entities, dt, 2);
                    activeIndex = 5;

                    return;
                }
            }
            else
            {
                ToggleSkipTexture(false);
            }


            // Otherwise click anywhere to continue cutscene
            if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
            {
                // Play SFX
                audioType.playSFX("UIHover");
            }

            if (inputType.isMousePressed(mouse.kMOUSE_BUTTON_LEFT) && !isNextCutscene)
            {
                //Console.WriteLine("clicked");
                //targetX = currentPos.x - xInterval;  // Set new target position
                //Console.WriteLine(targetX);

                // Fade out
                fading = true;
                SetButtonInteraction(false);
            }
        }

        private void FadeIn(double dt)
        {
            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
            colorType color = colorClass.color;

            color.a -= (float)(dt / 0.5); // Fade in
            if (color.a <= 0)
            {
                color.a = 0;
                entering = false;

                // Fade in finished, set button to be interactable
                SetButtonInteraction(true);
            }
            colorClass.color = color;
        }

        private void FadeOut(double dt)
        {
            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
            colorType color = colorClass.color;

            if (activeIndex < finalIndex)
            {
                color.a += (float)(dt / 0.5); // Fade out
                if (color.a >= 1)
                {
                    color.a = 1;

                    // Change cutscene img
                    activeIndex++;
                    SetCutsceneTexture(activeIndex);

                    fading = false;

                    // Re-enter with new cutscene
                    entering = true;
                }
                colorClass.color = color;
            }
            else
            {
                sceneType.endSceneTransition("Stage_Select", transitionFunction, entities, dt, 2);
            }
        }

        private void SetCutsceneTexture(int index)
        {
            textureComponentType cutsceneTex = getComponent<textureComponentType>();
            textureType newTex = cutsceneTex.texture;
            newTex.textureName = $"Cutscene{index}";
            cutsceneTex.texture = newTex;
        }

        private void ToggleSkipTexture(bool onHover)
        {
            textureComponentType tileTex = skipBtn.getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = onHover ? "Skip_Btn_Glow" : "Skip_Btn";
            tileTex.texture = newTex;
        }

        private void SetButtonInteraction(bool isInteractable)
        {
            colorComponentType btnColorClass = skipBtn.getComponent<colorComponentType>();
            colorType nextBtnColor = btnColorClass.color;
            nextBtnColor.a = isInteractable ? 1 : 0.5f;
            this.isInteractable = isInteractable;
            btnColorClass.color = nextBtnColor;
        }

        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region Visual Transition
            colorComponentType colorClass = entities[1].getComponent<colorComponentType>();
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