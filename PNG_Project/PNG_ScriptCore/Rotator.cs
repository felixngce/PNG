/* Start Header
*****************************************************************/
/*!
\file   Rotator.cs
\author Gan Kah Loke, g.kahloke, 2303193

\par	g.kahloke@digipen.edu

\date  Mar 10, 2025
\brief this is cs for the rotator behind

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
    public class Rotator : entityType
    {
        private float rotationSpeed = 0.16f;
        private xformComponentType transform;

        void onCreate()
        {
            transform = getComponent<xformComponentType>();
        }

        void onUpdate(double dt)
        {
            // Rotation
            xFormType tileTransform = transform.transform;
            tileTransform.rotation += rotationSpeed * (float)dt;
            transform.transform = tileTransform;
            
        }
    }
}

