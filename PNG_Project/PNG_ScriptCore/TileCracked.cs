/* Start Header
*****************************************************************/
/*!
\file   TileCracked.cs
\author Gan Kah Loke, g.kahloke, 2303193

\par	g.kahloke@digipen.edu

\date Mar 25, 2025
\brief this is cs for the tiles cracked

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
    public class tileCracked : Tile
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
            // On Empty
            if (grids == null || activeGrid.getActiveTile() != null) { return false; }
            return true;
        }

        protected override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
            if (grids == null) return;

            //// Filter the grids to get the grid on top of it
            //for (int i = 0; i < grids.Count(); i++)
            //{
            //    coordinate activeGridCoord = activeGrid.getGridCoordinate();
            //    coordinate itrGridCoord = grids[i].getGridCoordinate();
            //    int flipSign = activeGrid.getGridCoordinate().side == boardSide.left ? 1 : -1;
            //    coordinate targetGridCoord = new coordinate(activeGridCoord.x - (1 * flipSign), activeGridCoord.y, activeGridCoord.side);

            //    // If iterated grid is above active grid, it means the target grid is found
            //    if (itrGridCoord == targetGridCoord)
            //    {
            //        //Console.WriteLine("from grid coord: " + activeGrid.getGridCoordinate().x + "/" + activeGrid.getGridCoordinate().y);
            //        //Console.WriteLine("to grid coord: " + grids[i].getGridCoordinate().x + "/" + grids[i].getGridCoordinate().y);
            //        BoardController.Instance.handleTileShift(activeGrid, grids[i]);
            //        break;
            //    }
            //}
            base.triggerEffect(activeGrid, false);
        }
    }
}