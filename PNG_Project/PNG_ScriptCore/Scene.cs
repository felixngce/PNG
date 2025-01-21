using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class sceneManager
    {
        public void changeScene(string scene)
        {
            internalCall.changeScene(scene);
            sceneName = scene;
        }

        public void reloadScene()
        {
            internalCall.changeScene(sceneName);
        }

        private string sceneName;
    }
}
