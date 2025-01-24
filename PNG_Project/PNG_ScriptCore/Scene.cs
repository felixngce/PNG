using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public static class Scene
    {
        public static void loadScene(string scene, double transitionTime = 0)
        {
            internalCall.loadScene(scene, transitionTime);
        }

        static string getCurrentScene()
        {
            return internalCall.getCurrentScene();
        }


    }
}
