/* Start Header
*****************************************************************/
/*!
\file   UIController.cs
\author Harriman Yuen, harriman.yuen, 2301447
        Yu XiaoTing, xiaoting.yu, 2301512
        Sherrayne Chloe Tay, tay.h, 2301525
        Gan Kah Loke, g.kahloke, 2303193

\par	harriman.yuen@digipen.edu
        xiaoting.yu@digipen.edu
        tay.h@digipen.edu
        g.kahloke@digipen.edu

\date Mar 10, 2025
\brief this is cs for the controllers

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.IO;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static System.TimeZoneInfo;
using static System.Runtime.CompilerServices.RuntimeHelpers;

namespace png
{
    /// <summary>
    ///     Attached to restart button obj, to change
    /// </summary>
    public class UIController : entityType
    {
        private float delayTime = 1f;
        private double elapsedTime = 0f;
        private bool isDelayTransition = false;
        private bool initTransition = false;

        entityType[] transEntity = null;
        private bool entering = true;

        void onCreate()
        {
            //Get the transition entity (black texture)
            getReferencedEntities(ref transEntity);
            colorComponentType colorClass = transEntity[0].getComponent<colorComponentType>();

            colorType color = colorClass.color;

            gameController.Instance.gameControllerInit();
            moveManagerType.Instance.resetMoveHistory();

            color.a = 1;
            colorClass.color = color;

            //Play BGM
            audioType.playBGM("AirStageBGM");
            audioType.setBGMVol(audioType.getBGMVol());          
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
            if (gameController.Instance.isLevelRestarting())
            {
                sceneType.endSceneTransition(sceneType.getCurrentScene(), endTransitionFunction, transEntity, dt, 1.0);
            }
            #endregion

            if (gameController.Instance.isLevelRestarting()) return;

            //Activate onEnter Transition
            #region onEnter Transition
            if (entering)
            {
                entering = !sceneType.enterSceneTransition(enterTransitionFunction, transEntity, dt, 1.0);
            }
            #endregion
            else 
            {
                //Activate transition if exiting
                #region onExit transition
                if (gameController.Instance.endAnimation())
                {
                    isDelayTransition = true;
                }
                #endregion
            }

            // cheat code
            // if press W you win the level
            //if (inputType.isKeyClicked(keycodeType.kW))
            //{
            //    gameController.Instance.handleWin();
            //    ProgressionController.Instance.updateProgression();
            //}



            // If not dragging any tiles, enable hover over board grid highlights
            if (!gameController.Instance.getIsChecking() && !gameController.Instance.getIsDragTile() && !gameController.Instance.getIsChecking())
            {
                boardGrid[] allGrids = BoardController.Instance.getAllGrids();

                // Unhighlight all grids before checking hover state
                foreach (var grid in allGrids)
                {
                    if (grid.getGridType() == -1) continue;

                    grid.toggleHighlight(false);
                }

                // Find the hovered grid and highlight it + its opposite
                for (int i = 0; i < allGrids.Length; i++)
                {
                    boardGrid hoveredGrid = allGrids[i];
                    boardGrid oppGrid = BoardController.Instance.getOppositeGrid(hoveredGrid);

                    // Ignore invalid grids
                    if (hoveredGrid.getGridType() == -1 || oppGrid.getGridType() == -1) continue;

                    inputType.getCurMousePos(out vector2DType mousePos);
                    hoveredGrid.getTextureSize(out vector2DType texSize);

                    bool isHover = Utility.isAonB(mousePos, hoveredGrid.getComponent<positionComponentType>().pos.position, texSize.x, texSize.y);

                    if (isHover)
                    {
                        hoveredGrid.toggleHighlight(true);
                        oppGrid.toggleHighlight(true);
                        PlayGridHoverAnim(hoveredGrid);
                        PlayGridHoverAnim(oppGrid);
                        break;  // Stop checking after first hover match (performance optimization)
                    }
                    else
                    {
                        // If not hovering, stop the animation
                        StopGridHoverAnim(hoveredGrid);
                        StopGridHoverAnim(oppGrid);
                    }
                }
            }
            else
            {
                boardGrid[] allGrids = BoardController.Instance.getAllGrids();

                // Find the hovered grid and highlight it + its opposite
                for (int i = 0; i < allGrids.Length; i++)
                {
                    boardGrid hoveredGrid = allGrids[i];
                    boardGrid oppGrid = BoardController.Instance.getOppositeGrid(hoveredGrid);

                    // Ignore invalid grids
                    if (hoveredGrid.getGridType() == -1 || oppGrid.getGridType() == -1) continue;

                    // If not hovering, stop the animation
                    StopGridHoverAnim(hoveredGrid);
                    StopGridHoverAnim(oppGrid);
                }
            }
        }

        private void PlayGridHoverAnim(boardGrid grid)
        {
            animatorComponentType animatorData = grid.getComponent<animatorComponentType>();
            animatorType animator = animatorData.animator;
            animator.toPlay = true;
            animatorData.animator = animator;
        }

        private void StopGridHoverAnim(boardGrid grid)
        {
            animatorComponentType animatorData = grid.getComponent<animatorComponentType>();
            animatorType animator = animatorData.animator;
            animator.toPlay = false;
            animatorData.animator = animator;
        }

        public void Restart()
        {
            //restarting = true;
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
            //if (accumulatedTime > transitionTime - 0.5)
            //{
            //    audioType.stopBGM();
            //    accumulatedTime = transitionTime - 0.5;
            //}
            //audioType.setBGMVolAtTransition(audioType.getBGMVol() * (1.0f - accumulatedTime / (transitionTime - 0.5)));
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
            //if (accumulatedTime > 0.3)
            //{
            //    audioType.setBGMVolAtTransition(audioType.getBGMVol() * (accumulatedTime / transitionTime));
            //}
            //else
            //{
            //    audioType.setBGMVolAtTransition(0);
            //}
            #endregion
        }

        // TO CHANGE
        private string getSceneToLoad()
        {
            #region Level Select
            if (sceneType.getCurrentScene() == "Stage_Select")
            {
                return "Stage_Select";
            }
            else if (sceneType.getCurrentScene() == "Stage_Select_Gemini")
            {
                return "Stage_Select_Gemini";
            }
            else if (sceneType.getCurrentScene() == "Stage_Select_Libra")
            {
                return "Stage_Select_Libra";
            }
            else if (sceneType.getCurrentScene() == "Stage_Select_Aquarius")
            {
                return "Stage_Select_Aquarius";
            }
            #endregion

            #region Libra Level Scene Loads
            else if (sceneType.getCurrentScene() == "Game_Tutorial-1")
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
                

                if (ProgressionController.Instance.getLevelStatus("Libra", 5) == levelstatus.kCompleted)
                {
                    ProgressionController.Instance.updateProgression();
                    return "Game_Libra-6"; 
                }
                else {
                    //ProgressionController.Instance.updateProgression();
                    return "Game_Libra-5";
                        }
            }
            else if (sceneType.getCurrentScene() == "Game_Libra-5")
            {
                

                if (ProgressionController.Instance.getLevelStatus("Libra", 4) == levelstatus.kCompleted)
                {
                   //ProgressionController.Instance.updateProgression();
                     return "Game_Libra-6";
                }
                else
                {
                    // ProgressionController.Instance.updateProgression();
                    return "Game_Libra-4";
                }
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
                return "Libra_Complete";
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
                
                return "Gemini_Complete";
            }
         /*else if (sceneType.getCurrentScene() == "Game_Gemini-9")
            {
                StageSelectGemini.camTransit = false;
                return "Game_Gemini-10";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-10")
            {
                StageSelectGemini.camTransit = false;
                return "Game_Gemini-11";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-11")
            {
                StageSelectGemini.camTransit = false;
                return "Game_Gemini-12";
            }
            else if (sceneType.getCurrentScene() == "Game_Gemini-12")
            {
                StageSelectGemini.camTransit = false;
                return "Stage_Select_Gemini";
            }*/

            // else if (sceneType.getCurrentScene() == "Game_Gemini-12")
            // {
            //     StageSelectGemini.camTransit = false;
            //                     return "Stage_Select";

            // }


            //else if (sceneType.getCurrentScene() == "Game_Gemini-8")
            //{
            //    return "Game_Gemini-9";
            //}
            //else if (sceneType.getCurrentScene() == "Game_Gemini-9")
            //{
            //    return "Game_Gemini-10";
            //}
            //else if (sceneType.getCurrentScene() == "Game_Gemini-10")
            //{
            //    return "Game_Gemini-11";
            //}
            //else if (sceneType.getCurrentScene() == "Game_Gemini-11")
            //{
            //    return "Game_Gemini-12";
            //}
            //else if (sceneType.getCurrentScene() == "Game_Gemini-12")
            //{
            //    return "Stage_Select_Gemini";
            //}

            #endregion

            #region Aquarius Level Scene Loads
            else if (sceneType.getCurrentScene() == "Game_Aquarius-1")
            {
                return "Game_Aquarius-2";
            }
            else if (sceneType.getCurrentScene() == "Game_Aquarius-2")
            {
                return "Game_Aquarius-3";

            }
            else if (sceneType.getCurrentScene() == "Game_Aquarius-3")
            {
                return "Game_Aquarius-4";
            }
            else if (sceneType.getCurrentScene() == "Game_Aquarius-4")
            {
                if (ProgressionController.Instance.getLevelStatus("Aquarius", 6) == levelstatus.kCompleted)
                {
                    return "Game_Aquarius-7";
                }
                else
                {
                    if (ProgressionController.Instance.getLevelStatus("Aquarius", 5) == levelstatus.kCompleted)
                    {
                        return "Game_Aquarius-6";
                    }
                    else
                    {
                        return "Game_Aquarius-5";
                    }
                }
            }
            else if (sceneType.getCurrentScene() == "Game_Aquarius-5")
            {
                return "Game_Aquarius-6";
            }
            else if (sceneType.getCurrentScene() == "Game_Aquarius-6")
            {
                if (ProgressionController.Instance.getLevelStatus("Aquarius", 4) == levelstatus.kCompleted)
                {
                    return "Game_Aquarius-7";
                }
                else
                {
                    return "Game_Aquarius-4";
                }
            }
            else if (sceneType.getCurrentScene() == "Game_Aquarius-7")
            {
                return "Game_Aquarius-8";
            }
            else if (sceneType.getCurrentScene() == "Game_Aquarius-8")
            {
                return "Aquarius_Complete";
            }

            #endregion

            #region Bonus Level Scene Loads
            else if (sceneType.getCurrentScene() == "Game_Bonus-1")
            {
                return "Game_Bonus-2";
            }
            else if (sceneType.getCurrentScene() == "Game_Bonus-2")
            {
                return "Game_Bonus-3";
            }
            else if (sceneType.getCurrentScene() == "Game_Bonus-3")
            {
                return "Bonus_Level_Select";
            }

            #endregion

            return "Main_Menu"; // default
        }      
    }
}
