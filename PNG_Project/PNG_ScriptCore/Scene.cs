/* Start Header
*****************************************************************/
/*!
\file   Scene.cs
\author Harriman Yuen, harriman.yuen, 2301447

\par	harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the scene

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public static class sceneType
    {
        /*
        \brief
            Every transition function should follow this singature to create customed transition animation when exiting and entering scene
        \param entites
            entityType array, entity needed for transition animation
        \param accumulatedTime
            double, current elapsed time in the transition
        \param transitionTime
            double, time of a completed transition
        */
        public delegate void tranFuncType(entityType[] entities, double accumulatedTime, double transitionTime);

        /*
         \brief
            To call the customed end scene transition function once activated. Should be put in onUpdate() to update transition every frame.
        \param scene
            string, next scene name (without .png)
        \param transitionFunc
            customed transition function that follow the signature of delegate tranFuncType(above)
        \param transitionEntities
            entityType array, entities array that are used for transition animation
        \param
            double the delta time every frame
        \param transitionTime
            double, The complete transition time. Default is no transition if you don't put the argument
        \return NIL
        */
        public static void endSceneTransition(string scene, tranFuncType transitionFunc, entityType[] transitionEntities, double dt, double transitionTime = 0)
        {
            if (exiting)
            {
                if (accumulatedTransTime >= transTime)
                {
                    lastScene = getCurrentScene();
                    internalCall.loadScene(scene);
                    exiting = false;
                }
                transitionFunc(transitionEntities, accumulatedTransTime, transitionTime);
                accumulatedTransTime += dt;
            }
            else
            {
                accumulatedTransTime = 0;
                transTime = transitionTime;
                exiting = true;

            }
        }
        /*
         \brief
            To call the customed enter scene transition function once activated. Should be put in onUpdate() to update transition every frame.
        \param transitionFunc
            customed transition function that follow the signature of delegate tranFuncType(above)
        \param transitionEntities
            entityType array, entities array that are used for transition animation
        \param
            double, the delta time every frame
        \param transitionTime
            double, The complete transition time. Default is no transition if you don't put the argument
        \return
            bool, return true if transition is completed and false otherwise
        */
        public static bool enterSceneTransition(tranFuncType transitionFunc, entityType[] transitionEntities, double dt, double transitionTime = 0)
        {
            if (entering)
            {
                transitionFunc(transitionEntities, accumulatedTransTime, transitionTime);
                if (accumulatedTransTime >= transTime)
                {
                    entering = false;
                    return true;
                }
                accumulatedTransTime += dt;
            }
            else
            {
                accumulatedTransTime = 0;
                transTime = transitionTime;
                entering = true;
            }
            return false;
        }
        /* 
        \brief
            To get the current scene that you are on
        \return
            string, the current scene
        */
        public static string getCurrentScene()
        {
            return internalCall.getCurrentScene();
        }
        /*
        \brief
            Compare the last scene with the currentScene to see whether the scene restarted. Everytime restart and transition, last scene 
            will be updated(right at the end of endTransFunc()
        */
        public static bool isSceneRestarted()
        {
            return lastScene == getCurrentScene();
        }

        public static string getLastScene()
        {
            return lastScene;
        }

        private static double accumulatedTransTime;
        private static double transTime;
        private static bool exiting;
        private static bool entering;
        private static string lastScene;
    }
}
