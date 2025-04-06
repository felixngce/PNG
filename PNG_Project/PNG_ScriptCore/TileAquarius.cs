/* Start Header
*****************************************************************/
/*!
\file   TileAquarius.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu

\date   Mar 21, 2025
\brief  this is cs for the tiles aquarius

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
    public class TileAquarius : Tile
    {
        boardGrid currGridUp = null;
        boardGrid nextGridUp = null;

        boardGrid currGridDown = null;
        boardGrid nextGridDown = null;

        boardGrid currGridLeft = null;
        boardGrid nextGridLeft = null;

        boardGrid currGridRight = null;
        boardGrid nextGridRight = null;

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

            coordinate activeGridCoord = activeGrid.getGridCoordinate();
            bool hasUp = CheckDirPlaceable(activeGridCoord, Direction.up);
            bool hasDown = CheckDirPlaceable(activeGridCoord, Direction.down);
            bool hasLeft = CheckDirPlaceable(activeGridCoord, Direction.left);
            bool hasRight = CheckDirPlaceable(activeGridCoord, Direction.right);

            if (hasUp || hasDown || hasLeft || hasRight)
            {
                return true;
            }
            return false;
        }

        public override void undo(boardGrid targetGrid)
        {
            base.undo(targetGrid);

            BoardController.Instance.handleTileShift(nextGridUp, currGridUp);
            BoardController.Instance.handleTileShift(nextGridDown, currGridDown);
            BoardController.Instance.handleTileShift(nextGridLeft, currGridLeft);
            BoardController.Instance.handleTileShift(nextGridRight, currGridRight);
        }

        public override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
            // Push all tiles in grid directions
            // Assumed to be checked beforehand for placeable and referenced the respective grids accordingly
            if (currGridUp != null && currGridUp.getActiveTile() != null && currGridUp.getActiveTile() is TileCracked)
            {
                BoardController.Instance.handleTileCrack(currGridUp, nextGridUp);
            }
            else
            {
                BoardController.Instance.handleTileShift(currGridUp, nextGridUp);
            }
            if (currGridDown != null && currGridDown.getActiveTile() != null && currGridDown.getActiveTile() is TileCracked)
            {
                BoardController.Instance.handleTileCrack(currGridDown, nextGridDown);
            }
            else
            {
                BoardController.Instance.handleTileShift(currGridDown, nextGridDown);
            }
            if (currGridLeft != null && currGridLeft.getActiveTile() != null && currGridLeft.getActiveTile() is TileCracked)
            {
                BoardController.Instance.handleTileCrack(currGridLeft, nextGridLeft);
            }
            else
            {
                BoardController.Instance.handleTileShift(currGridLeft, nextGridLeft);
            }
            if (currGridRight != null && currGridRight.getActiveTile() != null && currGridRight.getActiveTile() is TileCracked)
            {
                BoardController.Instance.handleTileCrack(currGridRight, nextGridRight);
            }
            else
            {
                BoardController.Instance.handleTileShift(currGridRight, nextGridRight);
            }
            //BoardController.Instance.handleTileShift(currGridUp, nextGridUp);
            //BoardController.Instance.handleTileShift(currGridDown, nextGridDown);
            //BoardController.Instance.handleTileShift(currGridLeft, nextGridLeft);
            //BoardController.Instance.handleTileShift(currGridRight, nextGridRight);

            audioType.playSFX("TilePushAquarius");
            base.triggerEffect(activeGrid, true);
        }

        private bool CheckDirPlaceable(coordinate activeGridCoord, Direction dir)
        {
            coordinate targetGridCoord = activeGridCoord;
            coordinate nextTargetGridCoord = activeGridCoord;
            switch (dir)
            {
                case Direction.up:
                    targetGridCoord = new coordinate(activeGridCoord.x, activeGridCoord.y + 1, activeGridCoord.side);
                    nextTargetGridCoord = new coordinate(activeGridCoord.x, activeGridCoord.y + 2, activeGridCoord.side);
                    break;
                case Direction.down:
                    targetGridCoord = new coordinate(activeGridCoord.x, activeGridCoord.y - 1, activeGridCoord.side);
                    nextTargetGridCoord = new coordinate(activeGridCoord.x, activeGridCoord.y - 2, activeGridCoord.side);
                    break;
                case Direction.left:
                    targetGridCoord = new coordinate(activeGridCoord.x - 1, activeGridCoord.y, activeGridCoord.side);
                    nextTargetGridCoord = new coordinate(activeGridCoord.x - 2, activeGridCoord.y, activeGridCoord.side);
                    break;
                case Direction.right:
                    targetGridCoord = new coordinate(activeGridCoord.x + 1, activeGridCoord.y, activeGridCoord.side);
                    nextTargetGridCoord = new coordinate(activeGridCoord.x + 2, activeGridCoord.y, activeGridCoord.side);
                    break;
                default:
                    break;
            }

            // Check and set reference to target grids found
            boardGrid currGrid = null;
            boardGrid nextGrid = null;

            for (int i = 0; i < grids.Count(); i++)
            {
                // There is a tile adj to it in check dir
                if (targetGridCoord == grids[i].getGridCoordinate() && grids[i].getGridType() != -1 && grids[i].getActiveTile() != null)
                {
                    currGrid = grids[i];
                }

                if (nextTargetGridCoord == grids[i].getGridCoordinate() && grids[i].getGridType() != -1 && grids[i].getActiveTile() == null)
                {
                    nextGrid = grids[i];
                }
            }

            SetTargetGrids(currGrid, nextGrid, dir);

            // This would return true if current grid has a "push-able" tile and the next grid along the axis is an empty grid (not missing grid)
            // Note: no bool checks for "push-able" tiles unless needed
            return currGrid != null && nextGrid != null;
        }

        private void SetTargetGrids(boardGrid currGrid, boardGrid nextGrid, Direction dir)
        {
            switch (dir)
            {
                case Direction.up:
                    currGridUp = currGrid;
                    nextGridUp = nextGrid;
                    break;
                case Direction.down:
                    currGridDown = currGrid;
                    nextGridDown = nextGrid;
                    break;
                case Direction.left:
                    currGridLeft = currGrid;
                    nextGridLeft = nextGrid;
                    break;
                case Direction.right:
                    currGridRight = currGrid;
                    nextGridRight = nextGrid;
                    break;
                default:
                    break;
            }
        }

        enum Direction
        {
            up, down, left, right
        }
    }
}
