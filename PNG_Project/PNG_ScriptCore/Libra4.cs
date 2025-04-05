/* Start Header
*****************************************************************/
/*!
\file   Libra4.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu

\date   Mar 10, 2025
\brief  this is cs for libra level 4

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Libra4 : entityType
    {
        void onCreate()
        {
            string stage = "Libra";
            int level = 4;
            BoardController.Instance.initializeGrids(stage + level.ToString());
            ProgressionController.Instance.setCurrentLevel(stage, level);
            //ProgressionController.Instance.updateProgression();
            cameraType.setPosition(cameraType.defaultCameraPos);
        }

        void onUpdate(double dt)
        {
            //To put scene Specific code Here. Like next Scene, custom transition etc..
        }
    }
}
