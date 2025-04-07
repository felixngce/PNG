using System;
using System.Collections.Generic;

namespace png
{
    internal class LibraComplete : entityType
    {
        entityType[] entities;
        entityType tintEntity = null;

        private bool entering = true;
        private bool fading = false;
        private bool hasPlayedAnimation = false;

        private bool animationEnded = false;
        private double postAnimTimer = 0.0;

        private bool isLoading = false;

        spriteSheetComponentType tileSpriteSheet;
        animatorComponentType tileAnimator;

        void onCreate()
        {
            getReferencedEntities(ref entities);
            tintEntity = entities[0];

            // Fade-in default setup
            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 1;
            colorClass.color = color;

            // Play audio
            audioType.playBGM("AirStageBGM");
            audioType.setBGMVol(audioType.getBGMVol());
            audioType.playSFX("Note15");

            tileSpriteSheet = getComponent<spriteSheetComponentType>();
            tileAnimator = getComponent<animatorComponentType>();
        }

        void onUpdate(double dt)
        {
            if (isLoading)
            {
                sceneType.endSceneTransition("Stage_Select", transitionFunction, entities, dt, 1);
            }

            if (tileSpriteSheet != null && tileAnimator != null && !animationEnded)
            {
                if (tileSpriteSheet.spriteSheet.hasEnded)
                {
                    animationEnded = true;
                    postAnimTimer = 0.0; // Start counting after animation ends
                }
            }

            // Start delay countdown
            if (animationEnded && !fading)
            {
                postAnimTimer += dt;
                if (postAnimTimer >= 2.0) // 2 seconds delay
                {
                    fading = true; // Now start fading out
                }
            }

            if (entering)
            {
                FadeIn(dt);
            }

            if (fading)
            {
                FadeOut(dt);
            }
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

        private void FadeIn(double dt)
        {
            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
            colorType color = colorClass.color;

            color.a -= (float)(dt / 0.5); // Fade in over 0.5 seconds
            if (color.a <= 0)
            {
                color.a = 0;
                entering = false;
            }

            colorClass.color = color;
        }

        private void FadeOut(double dt)
        {
            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
            colorType color = colorClass.color;

            color.a += (float)(dt / 1.0); // Fade out over 1 second
            if (color.a >= 1)
            {
                color.a = 1;
                fading = false;
                isLoading = true;
            }

            colorClass.color = color;
        }
    }
}