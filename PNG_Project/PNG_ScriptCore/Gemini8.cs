using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Gemini8 : entityType
    {
        void onCreate()
        {
            //BoardController.Instance.initializeGrids("Gemini8");
            string stage = "Gemini";
            int level = 8;
            BoardController.Instance.initializeGrids(stage + level.ToString());
            ProgressionController.Instance.setCurrentLevel(stage, level);

            cameraType.setPosition(StageSelectGemini.defaultCameraPos);
        }

        void onUpdate(double dt)
        {
            //To put scene Specific code Here. Like next Scene, custom transition etc..
        }
    }
}
