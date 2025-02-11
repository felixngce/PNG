using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class BoardController
    {
        //private LeftBoard lBoard;
        //private RightBoard rBoard;

        private boardGrid[] leftGrids = Array.Empty<boardGrid>();
        private boardGrid[] rightGrids = Array.Empty<boardGrid>();
        private boardGrid[] combinedGrid = Array.Empty<boardGrid>();

        //int[] leftTileMap = { };
        //int[] rightTileMap = { };

        //public void SetTileMaps(int[] leftTileMap, int[] rightTileMap)
        //{
        //    this.leftTileMap = leftTileMap;
        //    this.rightTileMap = rightTileMap;
        //}

        public void SetLEntities(ref entityType[] leftEntities, int row, int col)
        {
            //int rowColSize = (int)Math.Sqrt((double)(leftEntities.Count()));
            Array.Resize(ref leftGrids, leftEntities.Count());

            for (int y = 0; y < row; y++)
            {
                for (int x = 0; x < col; x++)
                {
                    boardSide side = boardSide.left;
                    coordinate coord = new coordinate(x, y, side);
                    int entityIndex = (y * col) + x;
                    int gridType = getGridType(entityIndex, side);
                    entityType tileEntity = getActiveTile(entityIndex, side);

                    boardGrid grid = new boardGrid(tileEntity, coord, leftEntities[entityIndex].getComponent<positionComponentType>().pos, gridType, leftEntities[entityIndex].entityID);
                    //Console.WriteLine("l: " + coord.x + "/" + coord.y + ": type : " + gridType);
                    leftGrids[entityIndex] = grid;
                }
            }
        }

        public void SetREntities(ref entityType[] rightEntities, int row, int col)
        {
            //int rowColSize = (int)Math.Sqrt((double)(rightEntities.Count()));
            Array.Resize(ref rightGrids, rightEntities.Count());

            for (int y = 0; y < row; y++)
            {
                for (int x = 0; x < col; x++)
                {
                    boardSide side = boardSide.right;
                    coordinate coord = new coordinate(x, y, side);
                    int entityIndex = (y * col) + x;
                    int gridType = getGridType(entityIndex, side);
                    entityType tileEntity = getActiveTile(entityIndex, side);

                    boardGrid grid = new boardGrid(tileEntity, coord, rightEntities[entityIndex].getComponent<positionComponentType>().pos, gridType, rightEntities[entityIndex].entityID);
                    //Console.WriteLine("l: " + coord.x + "/" + coord.y + ": type : " + gridType);
                    rightGrids[entityIndex] = grid;
                }
            }
        }

        public static BoardController instance;

        public static BoardController Instance
        {
            get
            {
                if (instance == null)
                {
                    instance = new BoardController();
                }
                return instance;
            }
        }

        public void placeTile(boardGrid targetGrid, tile tile)
        {
            targetGrid.setActiveTile(tile);
        }
        
        public void handleTileShift(boardGrid fromGrid, boardGrid toGrid)
        {
            if (fromGrid == null) return;
            entityType fromActiveTile = fromGrid.getActiveTile();

            if (fromActiveTile != null && toGrid != null)
            {
                audioType.playSFX("TileShortPush");

                toGrid.handleTileMove(fromActiveTile);
                fromGrid.setActiveTile(null);

                toGrid.setGridType(fromGrid.getGridType());
                fromGrid.setGridType(0);
            }
        }

        #region Visual Aids
        public void highlightPlaceableGrids(tile tile)
        {
            for (int i = 0; i < leftGrids.Length; i++)
            {
                leftGrids[i].toggleHighlight(tile.getIsPlaceable(leftGrids[i]));
            }

            for (int j = 0; j < rightGrids.Length; j++)
            {
                rightGrids[j].toggleHighlight(tile.getIsPlaceable(rightGrids[j]));
            }
        }

        public void unhighlightAllGrids()
        {
            for (int i = 0; i < leftGrids.Length; i++)
            {
                leftGrids[i].toggleHighlight(false);
            }

            for (int j = 0; j < rightGrids.Length; j++)
            {
                rightGrids[j].toggleHighlight(false);
            }
        }
        #endregion

        public void checkBoardSymmetry()
        {
            for (int i = 0; i < leftGrids.Count(); i++)
            {
                if (leftGrids[i].getGridType() != rightGrids[i].getGridType())
                {
                    // No win
                    return;
                }
            }
            gameController.Instance.handleWin();
        }

        private int getGridType(int entityIndex, boardSide side)
        {
            int gridType = 0; // default 0 = empty grid; 1 = white star

            string sceneString = sceneType.getCurrentScene();

            if (sceneString == "Game_Libra-1")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                            gridType = 0;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-2")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 3:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-3")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                            gridType = 1;
                            break;
                        case 5:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                            gridType = 1;
                            break;
                        case 2:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-4")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 2:
                        case 6:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 4:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-5")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-6")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                        case 3:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 3:
                        case 4:
                        case 5:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-7")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 2:
                        case 3:
                        case 4:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                        case 2:
                        case 5:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-8")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                        case 5:
                        case 6:
                        case 7:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                        case 2:
                        case 4:
                        case 6:
                            gridType = 1;
                            break;
                        default:
                            gridType = 0;
                            break;
                    }
                    #endregion
                }
            }

            return gridType;
        }

        private entityType getActiveTile(int entityIndex, boardSide side)
        {
            entityType entID = null;

            string sceneString = sceneType.getCurrentScene();

            if (sceneString == "Game_Libra-1")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                            entID = new entityType(6);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
                else
                {
                }
            }
            else if (sceneString == "Game_Libra-2")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 3:
                            entID = new entityType(6);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                            entID = new entityType(22);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-3")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                            entID = new entityType(17);
                            break;
                        case 5:
                            entID = new entityType(18);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                            entID = new entityType(20);
                            break;
                        case 2:
                            entID = new entityType(31);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-4")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 2:
                            entID = new entityType(25);
                            break;
                        case 6:
                            entID = new entityType(26);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 4:
                            entID = new entityType(27);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-5")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                            entID = new entityType(6);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                            entID = new entityType(18);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-6")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                            entID = new entityType(18);
                            break;
                        case 3:
                            entID = new entityType(19);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 3:
                            entID = new entityType(20);
                            break;
                        case 4:
                            entID = new entityType(21);
                            break;
                        case 5:
                            entID = new entityType(22);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-7")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 2:
                            entID = new entityType(17);
                            break;
                        case 3:
                            entID = new entityType(18);
                            break;
                        case 4:
                            entID = new entityType(20);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                            entID = new entityType(29);
                            break;
                        case 2:
                            entID = new entityType(30);
                            break;
                        case 5:
                            entID = new entityType(31);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
            }
            else if (sceneString == "Game_Libra-8")
            {
                if (side == boardSide.left)
                {
                    #region Left Grid Types
                    switch (entityIndex)
                    {
                        case 1:
                            entID = new entityType(25);
                            break;
                        case 5:
                            entID = new entityType(26);
                            break;
                        case 6:
                            entID = new entityType(27);
                            break;
                        case 7:
                            entID = new entityType(28);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
                else
                {
                    #region Right Grid Types
                    switch (entityIndex)
                    {
                        case 0:
                            entID = new entityType(29);
                            break;
                        case 2:
                            entID = new entityType(30);
                            break;
                        case 4:
                            entID = new entityType(31);
                            break;
                        case 6:
                            entID = new entityType(32);
                            break;
                        default:
                            entID = null;
                            break;
                    }
                    #endregion
                }
            }
            
            return entID;
        }

        public boardGrid[] getAllGrids() 
        {
            return leftGrids.Concat(rightGrids).ToArray();
        }
    }
}
