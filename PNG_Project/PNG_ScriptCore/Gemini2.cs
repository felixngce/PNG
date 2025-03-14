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
            //BoardController.Instance.initializeGrids("Gemini2");
            string stage = "Gemini";
            int level = 2;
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
