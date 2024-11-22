using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class testObject : entityType
    {
        private positionComponentType objectPos;

        void onCreate()
        {
            objectPos = getComponent<positionComponentType>();
        }

        void onUpdate(double dt)
        {
            //get current translation
            objectPos = getComponent<positionComponentType>();
            //change the translation 
            vector2DType posVector = objectPos.pos;
            posVector.x += (float)1.0f * (float)dt;
            //pass back the updated pos
            objectPos.pos = posVector;
        }
    }
}
