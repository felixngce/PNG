using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal class TileStar : tile
    {
        protected override void onCreate()
        {
            base.onCreate();
        }

        protected override void onUpdate(double dt)
        {
            base.onUpdate(dt);
        }

        public override bool getIsPlaceable(boardGrid activeGrid)
        {
            if (grids == null || activeGrid.getActiveTile() == null) return false;

            for (int i = 0; i < grids.Count(); i++)
            {
                coordinate activeGridCoord = activeGrid.getGridCoordinate();
                coordinate itrGridCoord = grids[i].getGridCoordinate();
                coordinate targetGridCoord = new coordinate(activeGridCoord.x, activeGridCoord.y - 1, activeGridCoord.side);

                // If target coord is out of bounds, it is not placeable
                if (activeGridCoord.y - 1 < 0) { return false; }
            }
            return true;
        }

        protected override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
           
            base.triggerEffect(activeGrid, true);
        }
    }
}
