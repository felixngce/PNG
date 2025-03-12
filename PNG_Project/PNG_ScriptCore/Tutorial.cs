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
        entityType[] tilesEntity = null;
        int tileCount;
        private static bool won = false;
        colorComponentType clr;

        public static Tutorial Instance;
        void onCreate()
        {
            Instance = this;
            getReferencedEntities(ref tilesEntity);
            tileCount = tilesEntity.Length;

            string stage = "Tutorial";
            int level = 1;
            BoardController.Instance.initializeGrids(stage + level.ToString());
            ProgressionController.Instance.setCurrentLevel(stage, level);
            Console.WriteLine($"right grd");

        }

        void onUpdate(double dt)
        {


            if (won)
            {
                //audioType.stopBGM();

                /*getReferencedEntities(ref tilesEntity);
                tileCount = tilesEntity.Length;*/
                Console.WriteLine($"Max: {tileCount}");

                for (int i = 0; i<tileCount; i++)
                {
                    Console.WriteLine($"Count: {i}");
                    //tilesEntity[i].getComponent<>
                    //How to retrieve script component referenced entity.
                    //I want to only mark 
                    clr = tilesEntity[i].getComponent<colorComponentType>();
                    colorType color = clr.color;
                    color.a = 0;
                    clr.color = color;
                }
                /*clr = tilesEntity[16].getComponent<colorComponentType>();
                colorType color2 = clr.color;
                color2.a = 255;
                clr.color = color2;*/
            }
            else
            {
                Console.WriteLine($"Hello world");
            }
            /*bool exiting = true;
            #region Start Tutorial
            entityType transEntity = 0;
            if (exiting)
            {
                //sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
                sceneType.endSceneTransition("Game_Libra-1", transitionFunction, transEntity, dt, 2.5);
            }
            #endregion*/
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

        public bool getWon()
        {
            return won;
        }
        public void setWon(bool Win)
        {
            won = Win;
        }
    }

}
