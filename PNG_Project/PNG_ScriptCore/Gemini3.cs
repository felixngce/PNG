using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Gemini3 : entityType
    {
        void onCreate()
        {
            cameraType.setPosition(StageSelectLibra.defaultCameraPos);
            BoardController.Instance.initializeGrids("Gemini3");
            ProgressionController.Instance.setCurrentLevel("Gemini", 3);
            
        }

        void onUpdate(double dt)
        {
            //To put scene Specific code Here. Like next Scene, custom transition etc..
        }
    }
}
