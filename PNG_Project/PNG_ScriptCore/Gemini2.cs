using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Gemini2 : entityType
    {
        void onCreate()
        {
            cameraType.setPosition(StageSelectLibra.defaultCameraPos);
            BoardController.Instance.initializeGrids("Gemini2");
            ProgressionController.Instance.setCurrentLevel("Gemini", 2);
            
        }

        void onUpdate(double dt)
        {
            //To put scene Specific code Here. Like next Scene, custom transition etc..
        }
    }
}
