using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Gemini4 : entityType
    {
        void onCreate()
        {
            BoardController.Instance.initializeGrids("Gemini4");
            ProgressionController.Instance.setCurrentLevel("Gemini", 4);
            cameraType.setPosition(StageSelectLibra.defaultCameraPos);
        }

        void onUpdate(double dt)
        {
            //To put scene Specific code Here. Like next Scene, custom transition etc..
        }
    }
}
