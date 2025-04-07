using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal class AquariusComplete : entityType
    {
        entityType[] entities;
        entityType tintEntity = null;

        private bool fading = false;

        private bool animationEnded = false;
        private double postAnimTimer = 0.0;

        spriteSheetComponentType tileSpriteSheet;
        animatorComponentType tileAnimator;

        void onCreate()
        {
            getReferencedEntities(ref entities);
            tintEntity = entities[0];

            // Fade-in default setup
            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 0;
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
            if (fading)
            {
                sceneType.endSceneTransition("Ending_Cutscene", transitionFunction, entities, dt, 1);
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
        }


        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region Visual Transition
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
            audioType.setBGMVolAtTransition(audioType.getBGMVol() * (1.0f - accumulatedTime / (transitionTime - 0.5)));
            #endregion
        }
    }
}
