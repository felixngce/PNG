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

        public void TileUsed()
        {
            
        }

        //public void UpdateLayering(entityType entityType)
        //{
        //    for (int i = 0; i < tilesEntity.Count(); i++)
        //    {
        //        //positionComponentType pos = tilesEntity[i].getComponent<positionComponentType>();
        //        //int posZ = pos.
        //        //tilesEntity[i].
        //    }
        //}

        public bool IsInventoryEmpty()
        {
            return false;
        }
    }
}
