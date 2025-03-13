using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class gameController : entityType
    {
        public bool textAppear = true;
        public bool textDisappear = false;
        public bool textDisappearUp = false;

        private positionComponentType winOverlayPos;
        private ulong tileDragID = 0;
        private bool isChecking, isWin, isSliding = false; // isChecking disables the restart button if true

        public static gameController Instance;

        private float centerX = 0f;
        private float slideSpeed = 4000f; // Speed of sliding to the right
        private float stopThreshold = 1f; // Threshold to stop near the center

        void onCreate()
        {
            Instance = this;

            //winOverlayPos = getComponent<positionComponentType>();
            //if (winOverlayPos == null)
            //{
            //    Console.WriteLine("Position component is missing!");
            //    return;
            //}
        }

        void onUpdate(double dt)
        {
            //// Cheat code to instantly trigger win overlay
            ////if (!isSliding && inputType.isKeyPressed(keycodeType.kW))
            ////{
            ////    handleWin();
            ////}

            //if (isSliding)
            //{
            //    vector2DType winOverlayVector = winOverlayPos.pos;

            //    // Slide rapidly to the right
            //    if (Math.Abs(winOverlayVector.x - centerX) > stopThreshold)
            //    {
            //        float direction = Math.Sign(centerX - winOverlayVector.x); // +1 if moving right
            //        winOverlayVector.x += direction * slideSpeed * (float)dt;

            //        // Clamp to ensure it doesn't overshoot the center
            //        if (direction > 0 && winOverlayVector.x > centerX)
            //            winOverlayVector.x = centerX;
            //    }
            //    else
            //    {
            //        // Stop sliding
            //        winOverlayVector.x = centerX;
            //        isSliding = false; // Stop further updates
                    
            //    }

            //    winOverlayPos.pos = winOverlayVector;
            //}
           
        }

        public async void handleWin()
        {
            //Console.WriteLine("WIN");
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

        public bool endAnimation()
        {
            return isWin && !isSliding;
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
