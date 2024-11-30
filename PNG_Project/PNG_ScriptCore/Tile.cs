using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class tile : entityType
    {
        protected positionComponentType tilePos;

        protected virtual void onCreate()
        {
            tilePos = getComponent<positionComponentType>();
        }

        protected virtual void onUpdate(double dt)
        {
            if (inputType.isMousePressed(keycodeType.kLEFT))
            {
                //tilePos.pos = getmousepos;
            }
        }                     
    }
}
