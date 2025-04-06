/* Start Header
*****************************************************************/
/*!
\file   TileRight.cs
\author Gan Kah Loke, g.kahloke, 2303193

\par	g.kahloke@digipen.edu

\date Mar 10, 2025
\brief this is cs for the tiles right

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
    public class tileRight : Tile
    {
        boardGrid endGrid = null;

        public tileRight() : base(){ }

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
            // On Existing
            if (grids == null || activeGrid.getActiveTile() == null) return false;
            for (int i = 0; i < grids.Count(); i++)
            {
                coordinate activeGridCoord = activeGrid.getGridCoordinate();
                coordinate itrGridCoord = grids[i].getGridCoordinate();
                int flipSign = activeGrid.getGridCoordinate().side == boardSide.left ? 1 : -1;
                coordinate targetGridCoord = new coordinate(activeGridCoord.x + (1 * flipSign), activeGridCoord.y, activeGridCoord.side);

                // If target coord is out of bounds, it is not placeable
                if (activeGrid.getGridCoordinate().side == boardSide.left && activeGridCoord.x + 1 >= BoardController.Instance.getGridCol())
                {
                    return false;
                }
                else if (activeGrid.getGridCoordinate().side == boardSide.right && activeGridCoord.x - 1 < 0)
                {
                    return false;
                }
               
                // If grid above it has an active tile, it is not placeable
                if (itrGridCoord == targetGridCoord && (grids[i].getGridType() != 0 || grids[i].getActiveTile() != null)) { return false; }
            }
            return true;
        }
        public override void undo(boardGrid targetGrid)
        {
            base.undo(targetGrid);
            BoardController.Instance.handleTileShift(endGrid, targetGrid);
        }

        public override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
            if (grids == null) return;

            // Filter the grids to get the grid on top of it
            for (int i = 0; i < grids.Count(); i++)
            {
                coordinate activeGridCoord = activeGrid.getGridCoordinate();
                coordinate itrGridCoord = grids[i].getGridCoordinate();
                int flipSign = activeGrid.getGridCoordinate().side == boardSide.left ? 1 : -1;
                coordinate targetGridCoord = new coordinate(activeGridCoord.x + (1 * flipSign), activeGridCoord.y, activeGridCoord.side);

                // If iterated grid is above active grid, it means the target grid is found
                if (itrGridCoord == targetGridCoord)
                {
                    endGrid = grids[i];
                    if (activeGrid.getActiveTile() is TileCracked)
                    {
                        BoardController.Instance.handleTileCrack(activeGrid, endGrid);
                    }
                    else
                    {
                        BoardController.Instance.handleTileShift(activeGrid, endGrid);
                    }
                    
                    
                    break;
                }
            }
            base.triggerEffect(activeGrid, true);
        }
    }
}