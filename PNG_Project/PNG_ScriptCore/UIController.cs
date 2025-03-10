using System;
using System.IO;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static System.TimeZoneInfo;

namespace png
{
    /// <summary>
    ///     Attached to restart button obj, to change
    /// </summary>
    public class UIController : entityType
    {
        protected positionComponentType restartBtnPos;

        private float delayTime = 1f;
        private double elapsedTime = 0f;
        private bool isDelayTransition = false;
        private bool initTransition = false;

        entityType[] transEntity = null;
        public bool restarting = false; // to change
        bool entering = true;
        bool onUI = false;

        public static UIController Instance;

        void onCreate()
        {
            Instance = this; // To remove

            restartBtnPos = getComponent<positionComponentType>();
            //Get the transition entity (black texture)
            getReferencedEntities(ref transEntity);
            colorComponentType colorClass = transEntity[0].getComponent<colorComponentType>();

            colorType color = colorClass.color;

            color.a = 1;
            colorClass.color = color;

            //Play BGM
            audioType.playBGM("AirStageBGM");
            audioType.setBGMVol(0);
            
        }

        void onUpdate(double dt)
        {
            if (isDelayTransition)
            {
                elapsedTime += dt;
                if (elapsedTime >= delayTime)
                {
                    isDelayTransition = false;
                    sceneType.endSceneTransition(getSceneToLoad(), endTransitionFunction, transEntity, dt, 1f);
                }
            }

            //Activate transition if restarting
            #region restart Transition
            if (restarting)
            {
                sceneType.endSceneTransition(sceneType.getCurrentScene(), endTransitionFunction, transEntity, dt, 1.0);
            }
            #endregion

            if (restarting) return;

            //Activate onEnter Transition
            #region onEnter Transition
            if (entering)
            {
                entering = !sceneType.enterSceneTransition(enterTransitionFunction, transEntity, dt, 1.0);
            }
            #endregion
            else {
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

                    toggleHighlight(true);

                    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                    {
                        audioType.playSFX("Restart");
                        restarting = true;
                    }
                }
                else
                {
                    toggleHighlight(false);
                    onUI = false;
                }

                //Activate transition if exiting
                #region onExit transition
                if (gameController.Instance.endAnimation())
                {
                    isDelayTransition = true;
                }
                #endregion
            }

        }

        public void toggleHighlight(bool isHighlight)
        {
            textureComponentType tileTex = getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Restart_Button_Glow" : "Reset_Button";
            tileTex.texture = newTex;
        }

        void endTransitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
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
            audioType.setBGMVol(1.0 - accumulatedTime / (transitionTime - 0.5));
            #endregion
        }

        void enterTransitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region Visual Transition
            colorComponentType colorClass = entities[0].getComponent<colorComponentType>();

            colorType color = colorClass.color;

            if (!initTransition)
            {
                color.a = 1.0f;
                initTransition = true;
            }

            color.a = 1.0f - (float)(accumulatedTime / transitionTime);
            colorClass.color = color;
            #endregion

            #region Audio Transition
            if (accumulatedTime > 0.3)
            {
                audioType.setBGMVol(accumulatedTime / transitionTime);
            }
            else
            {
                audioType.setBGMVol(0);
            }

            #endregion
        }

        // TO CHANGE
        private string getSceneToLoad()
        {
            #region Libra Level Scene Loads
            if (sceneType.getCurrentScene() == "Game_Libra-1")
            {
                return "Game_Libra-2";
            }
            else if (sceneType.getCurrentScene() == "Game_Libra-2")
            {
                return "Game_Libra-3";
            }
            else if (sceneType.getCurrentScene() == "Game_Libra-3")
            {
                return "Game_Libra-4";
            }
            else if (sceneType.getCurrentScene() == "Game_Libra-4")
            {
                return "Game_Libra-5";
            }
            else if (sceneType.getCurrentScene() == "Game_Libra-5")
            {
                return "Game_Libra-6";
            }
            else if (sceneType.getCurrentScene() == "Game_Libra-6")
            {
                return "Game_Libra-7";
            }
            else if (sceneType.getCurrentScene() == "Game_Libra-7")
            {
                return "Game_Libra-8";
            }
            else if (sceneType.getCurrentScene() == "Game_Libra-8")
            {
                return "Game_Gemini-1";
            }
            #endregion

            #region Gemini Level Scene Loads
            else if (sceneType.getCurrentScene() == "Game_Gemini-1")
            {
                return "Game_Gemini-2";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-2")
            {
                return "Game_Gemini-3";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-3")
            {
                return "Game_Gemini-4";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-4")
            {
                return "Game_Gemini-5";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-5")
            {
                return "Game_Gemini-6";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-6")
            {
                return "Game_Gemini-7";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-7")
            {
                return "Game_Gemini-8";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-8")
            {
                return "Game_Gemini-9";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-9")
            {
                return "Game_Gemini-10";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-10")
            {
                return "Game_Gemini-11";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-11")
            {
                return "Game_Gemini-12";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-12")
            {
                return "Stage_Select";
            }
            #endregion

            return "Main_Menu"; // default
        }
    }
}
