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
        private positionComponentType winOverlayPos;
        private bool isWin = false;

        public static gameController Instance;

        void onCreate()
        {
            if (Instance == null)
            {
                Instance = this;
            }

            new boardController();
            winOverlayPos = getComponent<positionComponentType>();
        }
        
        void onUpdate(double dt)
        {
            winOverlayPos = getComponent<positionComponentType>();
            winOverlayPos.pos = new vector2DType(winOverlayPos.pos.x - 10f * (float)dt, winOverlayPos.pos.y);
            //if (isWin)
            //{
            //    vector2DType winOverlayVector = winOverlayPos.pos;
            //    if (inputType.isKeyPressed(keycodeType.kW)) winOverlayVector.y -= 100f * (float)dt;
            //    if (inputType.isKeyPressed(keycodeType.kA)) winOverlayVector.x -= 100f * (float)dt;
            //    if (inputType.isKeyPressed(keycodeType.kS)) winOverlayVector.y += 100f * (float)dt;
            //    if (inputType.isKeyPressed(keycodeType.kD)) winOverlayVector.x += 100f * (float)dt;
            //    Console.WriteLine("shifting");

            //    winOverlayVector.x -= 100f * (float)dt;
            //    winOverlayPos.pos = winOverlayVector;
            //}
        }

        public void handleWin()
        {
            Console.WriteLine("WIN");
            isWin = true;
        }
    }
}
