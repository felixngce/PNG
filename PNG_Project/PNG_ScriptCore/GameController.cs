/* Start Header
*****************************************************************/
/*!
\file   GameController.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the game controller

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class gameController
    {
        //private positionComponentType winOverlayPos;
        private ulong tileDragID = 0;
        private bool isChecking, isWin, isSliding = false; // isChecking disables the restart button if true

        private int tileCount;

        public enum pauseMenuStateType
        {
            kPlaying,
            kPaused,
            kOption,
            kHowToPlay,
        }
        private pauseMenuStateType pauseMenuState = pauseMenuStateType.kPlaying;

        private bool isRestartBtnGlow = false;
        private bool isShowEncouragement = false;
        private bool LevelRestarting = false;

        public class textBox
        {
            private Tile currentOwner = null;

            public void useTextBox(Tile tile)
            {
                if (currentOwner == null)
                {
                    currentOwner = tile;
                }
                else if (currentOwner != tile)
                {
                    Console.WriteLine("Collide with other");
                }
            }
            public void releaseTextBox()
            {
                currentOwner = null;
            }
            public bool haveOwner()
            {
                return currentOwner != null;
            }
            public bool isOwner(Tile tile)
            {
                return haveOwner() && currentOwner == tile;
            }

            
        }

        public textBox defaultTextbox = new textBox();

        private static gameController instance;

        public static gameController Instance
        {
            get
            {
                if (instance == null)
                {
                    instance = new gameController();
                }
                return instance;
            }
        }

        /*
            Reset at the start of the level 
        */
        public void gameControllerInit()
        {
            resetIsWin();
            setLevelRestarting(false);
            setRestartBtnGlow(false);
            setShowEncouragement(false);
            setPauseMenuState(pauseMenuStateType.kPlaying);
        }

        public void setTileCount(int count)
        {
            tileCount = count;
        }

        public void tileUsed()
        {
            tileCount--;
        }
        public void undoTileUsed()
        {
            tileCount++;
        }

        public bool IsInventoryEmpty()
        {
            return tileCount == 0;
        }

        public void setPauseMenuState(pauseMenuStateType state)
        {
            pauseMenuState = state;
        }

        public pauseMenuStateType getPauseMenuState()
        {
            return pauseMenuState;
        }

        public void setRestartBtnGlow(bool glow)
        {
            isRestartBtnGlow = glow;
        }

        public void setShowEncouragement(bool encourage)
        {
            isShowEncouragement = encourage;
        }

        public bool getRestartBtnGlow()
        {
            return isRestartBtnGlow;
        }

        public bool getShowEncouragement()
        {
            return isShowEncouragement;
        }

        public bool isLevelRestarting()
        {
            return LevelRestarting;
        }

        public void setLevelRestarting(bool restarting)
        {
            LevelRestarting = restarting;
        }

        public async void handleWin()
        {
            audioType.playSFX("LevelSolved");
            string scene = internalCall.getCurrentScene();
            await Task.Delay(500);
            isWin = true;
            //isSliding = true; // Trigger sliding on win /// HIDE SOLVED OVERLAY FOR NOW
        }

        public void setIsChecking()
        {
            isChecking = true;
        }

        public bool getIsChecking()
        {
            return isChecking;
        }

        public bool getIsWin()
        {
            return isWin;
        }

        public void resetIsWin()
        {
            isWin = false;
            isChecking = false;
        }

        public bool endAnimation()
        {
            return isWin && !isSliding;
        }

        public bool getIsDragTile()
        {
            return tileDragID != 0;
        }

        public void setDragTile(ulong entityID)
        {
            tileDragID = entityID;
        }

        public bool canDragTile(ulong entityID)
        {
            //Check whether level is ongoing and if player not dragging any tile or dragging the current tile
            return !getIsWin() && (tileDragID == 0 || tileDragID == entityID);
        }
    }
}
