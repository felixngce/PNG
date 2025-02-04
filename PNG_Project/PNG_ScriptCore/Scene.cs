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
            To load a new scene and decide the transition time. There is only 1 type of transition right now. You can decide the length
            of the transition.
        \param scene
            string, scene name (without .png)
        \param transitionTime
            double, The fade in fade out transition timing. Defalut is no transition if you dont put the argument
        \return NIL
        */
        public static void loadScene(string scene, double transitionTime = 0)
        {
            internalCall.loadScene(scene, transitionTime);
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


    }
}
