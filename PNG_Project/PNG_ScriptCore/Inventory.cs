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
        int tileCount;

        public static Inventory Instance;

        void onCreate()
        {
            Instance = this;
            getReferencedEntities(ref tilesEntity);
            tileCount = tilesEntity.Length;

        }

        void onUpdate(double dt)
        {

        }

        public void TileUsed()
        {
            tileCount--;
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
            return tileCount == 0;
        }
    }
}
