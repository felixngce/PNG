using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class tileUp : tile
    {
        protected override void onCreate()
        {
            base.onCreate();
        }

        protected override void onUpdate(double dt)
        {
            base.onUpdate(dt);
        }

        protected override bool getIsPlaceable(boardGrid activeGrid)
        {
            return activeGrid.getGridType() != 0; // Not empty grid
        }

        protected override void triggerEffect(boardGrid activeGrid)
        {
            base.triggerEffect(activeGrid);

            if (grids == null) return;

            // Filter the grids to get the grid on top of it
            for (int i = 0; i < grids.Count(); i++)
            {
                coordinate activeGridCoord = activeGrid.getGridCoordinate();
                coordinate targetGridCoord = grids[i].getGridCoordinate();

                // If iterated grid is above active grid, it means the target grid is found
                // y + 1 as tile targets upwards
                if (activeGridCoord.side == targetGridCoord.side &&
                    activeGridCoord.y + 1 == targetGridCoord.y)
                {
                    //boardController.Instance.handleTileShift(activeGridCoord, targetGridCoord);
                }
            }
        }
    }
}