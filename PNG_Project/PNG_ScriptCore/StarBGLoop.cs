/* Start Header
*****************************************************************/
/*!
\file   StarBGLoop.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the bg loop for star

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
    public class StartBGLoop : entityType
    {
        protected positionComponentType bgPos;
        protected vector2DType startPos;

        //private float startX = 1390f;
        private float endX = -2330f;
        private float slideSpeed = 120f; // Speed of sliding to the left

        protected virtual void onCreate()
        {
            bgPos = getComponent<positionComponentType>();
            startPos = bgPos.pos.position;
        }

        protected virtual void onUpdate(double dt)
        {
            posType tempPos = bgPos.pos;

            // Slide slowly to the left
            if (tempPos.position.x > endX)
            {
                tempPos.position.x -= slideSpeed * (float)dt;
                bgPos.pos = tempPos;
            }
            else
            {
                // Reloop pos
                tempPos.position = startPos;
                bgPos.pos = tempPos;
            }
        }
    }
}
