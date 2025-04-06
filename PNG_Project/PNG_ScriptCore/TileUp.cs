/* Start Header
*****************************************************************/
/*!
\file   TileUp.cs
\author Gan Kah Loke, g.kahloke, 2303193

\par	g.kahloke@digipen.edu

\date   Mar 10, 2025
\brief  this is cs for the tiles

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
    public class tileUp : Tile
    {
        boardGrid endGrid = null;

        protected override void onCreate()
        {
            base.onCreate();
        }
        protected override void onUpdate(double dt)
        {
            base.onUpdate(dt);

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
        public override bool getIsPlaceable(boardGrid activeGrid)
        {
            // On Existing
            if (grids == null || activeGrid.getActiveTile() == null) return false;

            for (int i = 0; i < grids.Count(); i++)
            {
                coordinate activeGridCoord = activeGrid.getGridCoordinate();
                coordinate itrGridCoord = grids[i].getGridCoordinate();
                coordinate targetGridCoord = new coordinate(activeGridCoord.x, activeGridCoord.y + 1, activeGridCoord.side);

                // If target coord is out of bounds, it is not placeable
                if (activeGridCoord.y + 1 >= BoardController.Instance.getGridRow()) { return false; }

                // If grid above it has an active tile, it is not placeable
                if (itrGridCoord == targetGridCoord && (grids[i].getGridType() == -1 || grids[i].getActiveTile() != null)) { return false; }
            }
            return true;
        }
        public override void undo(boardGrid targetGrid)
        {
            base.undo(targetGrid);
            BoardController.Instance.handleTileShift(endGrid, targetGrid);
            endGrid = null;
        }

        public override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
            if (grids == null) return;

            // Filter the grids to get the grid on top of it
            for (int i = 0; i < grids.Count(); i++)
            {
                coordinate activeGridCoord = activeGrid.getGridCoordinate();
                coordinate itrGridCoord = grids[i].getGridCoordinate();
                coordinate targetGridCoord = new coordinate(activeGridCoord.x, activeGridCoord.y + 1, activeGridCoord.side);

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