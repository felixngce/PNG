/* Start Header
*****************************************************************/
/*!
\file   Tutorial.cs
\author Harriman Yuen, harriman.yuen, 2301447
        Soo En Serene, s.enserene, 2301500

\par	harriman.yuen@digipen.edu
        s.enserene@digipen.edu
     
\date Mar 10, 2025
\brief this is cs for the tutorial page

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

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
        //0: the first text
        //1: Arrow
        //2: Text After completed
        //3: back Tint for tutorial
        entityType[] tilesEntity = null;
        colorComponentType clr;
        void onCreate()
        {
            getReferencedEntities(ref tilesEntity);

            string stage = "Libra";
            int level = 1;
            BoardController.Instance.initializeGrids(stage + level.ToString());
            ProgressionController.Instance.setCurrentLevel(stage, level);
            cameraType.setPosition(cameraType.defaultCameraPos);
        }

        void onUpdate(double dt)
        {
            //win liao
            if (gameController.Instance.IsInventoryEmpty())
            {
                //Show the second text only but unshow the rest
                colorType color;
                for (int i = 0; i < tilesEntity.Count(); ++i)
                {
                    clr = tilesEntity[i].getComponent<colorComponentType>();
                    color = clr.color;
                    color.a = 0;
                    clr.color = color;
                }
                clr = tilesEntity[2].getComponent<colorComponentType>();
                color = clr.color;
                color.a = 1;
                clr.color = color;
            }

        }
    }

}
