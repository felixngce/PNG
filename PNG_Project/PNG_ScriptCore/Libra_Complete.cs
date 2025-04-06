//using System;
//using System.Collections.Generic;
//using System.Linq;
//using System.Text;
//using System.Threading.Tasks;

//namespace png
//{
//    internal class Libra_Complete : entityType
//    {

//        entityType[] entities;
//        entityType tintEntity = null;
//        positionComponentType cutscenePos;
//        int activeIndex = 1;
//        private bool entering = true;
//        private bool fading = false;
//        private bool isInteractable = false;

//        bool isNextCutscene = false;
//        int cutscenes = 3;
//        void onCreate()
//        {
//            getReferencedEntities(ref entities);
//            // Fade in default
//            tintEntity = entities[1];
//            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
//            colorType color = colorClass.color;
//            color.a = 1;
//            colorClass.color = color;
            
//            cutscenePos = getComponent<positionComponentType>();
//            //currentPos = cutscenePos.pos;

//            SetCutsceneTexture(activeIndex);
//            //Play BGM
//            audioType.playBGM("AirStageBGM"); // cutscene bgm?
//            audioType.setBGMVol(audioType.getBGMVol());
//        }

//        void onUpdate(double dt)
//        {
//            //Activate onEnter Transition
//            #region onEnter Transition
//            if (entering)
//            {
//                // Fade in
//                FadeIn(dt);
//            }
//            #endregion

//            if (fading)
//            {
//                // Fade out
//                FadeOut(dt);
//            }

//            // Handle button clicks
//            internalCall.getSceneMousePosition(out vector2DType mousePos);

//            animatorComponentType tileAnimator = getComponent<animatorComponentType>();
//            animatorType tempAnimator = tileAnimator.animator;

//            tempAnimator.controllerName = tileAnimator.animator.controllerName;
//            tempAnimator.toPlay = true;

//            tileAnimator.animator = tempAnimator;
//            spriteSheetComponentType spriteSheet = getComponent<spriteSheetComponentType>();
//            if (spriteSheet.spriteSheet.hasEnded)
//            {

//                loadScene(dt);
//                activeIndex = 3;
//                return;
//            }

//        }

//        void loadScene(double dt)
//        {
//            sceneType.endSceneTransition("Stage_Select", transitionFunction, entities, dt, 2);
//        }

//        private void SetCutsceneTexture(int index)
//        {
//            textureComponentType cutsceneTex = getComponent<textureComponentType>();
//            textureType newTex = cutsceneTex.texture;
//            newTex.textureName = $"Cutscene{index}";
//            cutsceneTex.texture = newTex;
//        }

//        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
//        {
//            #region Visual Transition
//            colorComponentType colorClass = entities[1].getComponent<colorComponentType>();
//            colorType color = colorClass.color;
//            color.a = (float)(accumulatedTime / transitionTime);
//            colorClass.color = color;
//            #endregion

//            #region Audio Transition
//            if (accumulatedTime > transitionTime - 0.5)
//            {
//                audioType.stopBGM();
//                accumulatedTime = transitionTime - 0.5;
//            }
//            audioType.setBGMVolAtTransition(audioType.getBGMVol() * (1.0f - accumulatedTime / (transitionTime - 0.5)));
//            #endregion
//        }

//        private void FadeIn(double dt)
//        {
//            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
//            colorType color = colorClass.color;

//            color.a -= (float)(dt / 0.5); // Fade in
//            if (color.a <= 0)
//            {
//                color.a = 0;
//                entering = false;

//                // Fade in finished, set button to be interactable
//            }
//            colorClass.color = color;
//        }

//        private void FadeOut(double dt)
//        {
//            colorComponentType colorClass = tintEntity.getComponent<colorComponentType>();
//            colorType color = colorClass.color;

//            if (activeIndex < cutscenes)
//            {
//                color.a += (float)(dt / 0.5); // Fade out
//                if (color.a >= 1)
//                {
//                    color.a = 1;

//                    // Change cutscene img
//                    activeIndex++;
//                    SetCutsceneTexture(activeIndex);

//                    fading = false;

//                    // Re-enter with new cutscene
//                    entering = true;
//                }
//                colorClass.color = color;
//            }
//            else
//            {
//                sceneType.endSceneTransition("Stage_Select", transitionFunction, entities, dt, 2);
//            }
//        }
//    }
//}
