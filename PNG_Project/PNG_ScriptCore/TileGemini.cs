using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class TileGemini : Tile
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
            if (grids == null || activeGrid == null || activeGrid.getGridType() == 0) return false;

            boardGrid oppositeGrid = BoardController.Instance.getOppositeGrid(activeGrid);       

            if (oppositeGrid == null) return false;
            
            // Both grids exists
            if (activeGrid.getGridType() != -1 && oppositeGrid.getGridType() != -1)
            {
                // Not placeable if both grids contains no active tiles
                if (activeGrid.getActiveTile() == null && oppositeGrid.getActiveTile() == null)
                {
                    return false;
                }
                // If either one has a tile, its placeable/swappable
                return true;
            }
            // Not placeable if either grids does not exist
            return false;
        }

        protected override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
            boardGrid oppositeGrid = BoardController.Instance.getOppositeGrid(activeGrid);
            BoardController.Instance.handleTileSwap(activeGrid, oppositeGrid);
            audioType.playSFX("TileSwap");
            base.triggerEffect(activeGrid, true);
        }
    }
}
