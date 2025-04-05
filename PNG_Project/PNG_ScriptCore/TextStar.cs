/* Start Header
*****************************************************************/
/*!
\file   TextStar.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the text star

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
    class TextStar : entityType
    {
        void onCreate()
        {

        }

        void onUpdate(double dt)
        {
            //if (gameController.Instance.textDisappear == false)
            //{
            //    MakePopUpInvisible();
            //}
            //else
            //{
            //    MakePopUpVisible();
            //}
        }

        private void MakePopUpVisible()
        {
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 1;
            colorClass.color = color;
        }

        private void MakePopUpInvisible()
        {
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 0;
            colorClass.color = color;
        }
    }
}
