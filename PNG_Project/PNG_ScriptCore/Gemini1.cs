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
            //BoardController.Instance.initializeGrids("Gemini1");
            string stage = "Gemini";
            int level = 1;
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
