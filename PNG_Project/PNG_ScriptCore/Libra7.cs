using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Libra7 : entityType
    {
        void onCreate()
        {
            string stage = "Libra";
            int level = 7;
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
