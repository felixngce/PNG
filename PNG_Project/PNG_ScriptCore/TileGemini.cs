/* Start Header
*****************************************************************/
/*!
\file   TileGemini.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the tiles gemini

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
    public class TileGemini : Tile
    {
        boardGrid oppositeGrid = null;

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

        public override void undo(boardGrid targetGrid)
        {
            base.undo(targetGrid);
            BoardController.Instance.handleTileSwap(oppositeGrid, targetGrid, true);
        }

        public override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
            oppositeGrid = BoardController.Instance.getOppositeGrid(activeGrid);
            BoardController.Instance.handleTileSwap(activeGrid, oppositeGrid, false);
            audioType.playSFX("TileSwap");
            base.triggerEffect(activeGrid, true);
        }
    }
}
