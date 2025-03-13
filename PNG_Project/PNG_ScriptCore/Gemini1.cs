using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection.Emit;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Gemini1 : entityType
    {
        void onCreate()
        {
            cameraType.setPosition(StageSelectLibra.defaultCameraPos);
            BoardController.Instance.initializeGrids("Gemini1");
            ProgressionController.Instance.setCurrentLevel("Gemini", 1);
            
        }

        void onUpdate(double dt)
        {
            //To put scene Specific code Here. Like next Scene, custom transition etc..
        }
    }
}
