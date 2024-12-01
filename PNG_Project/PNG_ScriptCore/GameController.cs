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
        //boardController boardControllerData;
        //private boardController boardControllerInst;
        //protected positionComponentType tilePos;
        //protected positionComponentType tilePos;

        void onCreate()
        {
            new boardController();
            //boardControllerData = new boardController();
            //tilePos = getComponent<positionComponentType>();
        }

        void onUpdate(double dt)
        {
            

        }
    }
}
