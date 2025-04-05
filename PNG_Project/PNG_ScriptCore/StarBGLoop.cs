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
        private positionComponentType bgPos;
        private vector2DType startPos;

        private double fadeInDuration = 2.0;
        private double fadeOutDuration = 4.0;
        private bool isFadingIn = false;

        private void onCreate()
        {
            bgPos = getComponent<positionComponentType>();
            startPos = bgPos.pos.position;
        }

        private void onUpdate(double dt)
        {
            if (isFadingIn)
            {
                FadeOut(dt);
            }
            else
            {
                FadeIn(dt);
            }
        }

        private void FadeOut(double dt)
        {
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;

            color.a -= (float)(dt / fadeOutDuration);
            if (color.a <= 0)
            {
                color.a = 0;
                isFadingIn = false;
            }
            colorClass.color = color;
        }

        private void FadeIn(double dt)
        {
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            
            color.a += (float)(dt / fadeInDuration);
            if (color.a >= 1)
            {
                color.a = 1;
                isFadingIn = true;
            }
            colorClass.color = color;
        }
    }
}
