/* Start Header
*****************************************************************/
/*!
\file   Factory.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par    harriman.yuen@digipen.edu
\date   Nov 29, 2024
\brief  This contains definition of the Factory and its related function

Copyright (C) 2024 DigiPen Institute of Technology.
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
    public static class factoryType
    {
        public static entityType loadPrefab(string prefabName)
        {
            return new entityType(internalCall.loadPrefab(prefabName));
        }

        public static void removeEntity(ulong entityID)
        {
            internalCall.removeEntity(entityID);
        }
    }
}
