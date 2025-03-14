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
            //BoardController.Instance.initializeGrids("Gemini3");
            string stage = "Gemini";
            int level = 3;
            BoardController.Instance.initializeGrids(stage + level.ToString());
            ProgressionController.Instance.setCurrentLevel(stage, level);
            cameraType.setPosition(StageSelectLibra.defaultCameraPos);
            
        }

        void onUpdate(double dt)
        {
            //To put scene Specific code Here. Like next Scene, custom transition etc..
        }
    }
}
