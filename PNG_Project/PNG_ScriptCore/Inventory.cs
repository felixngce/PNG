/* Start Header
*****************************************************************/
/*!
\file   Inventory.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the inventory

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
    public class Inventory : entityType
    {
        entityType[] tilesEntity = null;

        void onCreate()
        {
            getReferencedEntities(ref tilesEntity);
            gameController.Instance.setTileCount(tilesEntity.Length);
        }

        void onUpdate(double dt)
        {

        }

        //public void TileUsed()
        //{
            
        //}

        //public void UpdateLayering(entityType entityType)
        //{
        //    for (int i = 0; i < tilesEntity.Count(); i++)
        //    {
        //        //positionComponentType pos = tilesEntity[i].getComponent<positionComponentType>();
        //        //int posZ = pos.
        //        //tilesEntity[i].
        //    }
        //}

        //public bool IsInventoryEmpty()
        //{
        //    return false;
        //}
    }
}
