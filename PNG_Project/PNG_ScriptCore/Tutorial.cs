using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Tutorial : entityType
    {
        void onCreate()
        {
            string stage = "Tutorial";
            int level = 100;
            BoardController.Instance.initializeGrids(stage + level.ToString());
            ProgressionController.Instance.setCurrentLevel(stage, level);
        }

        void onUpdate(double dt)
        {

            bool exiting = true;
            #region Start Game
            entityType transEntity = 0;
            if (exiting)
            {
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
            }
            #endregion
            //To put scene Specific code Here. Like next Scene, custom transition etc..1
            
        }


        void transitionFunction(entityType[] entities, double accumulatedTime, double transitionTime)
        {
            #region Visual Transition
            colorComponentType colorClass = entities[0].getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = (float)(accumulatedTime / transitionTime);
            colorClass.color = color;
            #endregion

            #region Audio Transition
            if (accumulatedTime > transitionTime - 0.5)
            {
                audioType.stopBGM();
                accumulatedTime = transitionTime - 0.5;
            }
            audioType.setBGMVol(1.0 - accumulatedTime / (transitionTime - 0.5));
            #endregion
        }
    }
}
