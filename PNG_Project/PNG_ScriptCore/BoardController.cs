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

        public void SetLEntities(ref entityType[] leftEntities)
        {
            int rowColSize = (int)Math.Sqrt((double)(leftEntities.Count()));
            Array.Resize(ref leftGrids, leftEntities.Count());

            for (int y = 0; y < rowColSize; y++)
            {
                for (int x = 0; x < rowColSize; x++)
                {
                    boardSide side = boardSide.left;
                    coordinate coord = new coordinate(x, y, side);
                    int entityIndex = (y * rowColSize) + x;
                    int gridType = getGridType(entityIndex, side);
                    entityType tileEntity = getActiveTile(entityIndex, side);

                    boardGrid grid = new boardGrid(tileEntity, coord, leftEntities[entityIndex].getComponent<positionComponentType>().pos, gridType, leftEntities[entityIndex].entityID);
                    //Console.WriteLine("l: " + coord.x + "/" + coord.y + ": type : " + gridType);
                    leftGrids[entityIndex] = grid;
                }
            }
        }

        public void SetREntities(ref entityType[] rightEntities)
        {
            int rowColSize = (int)Math.Sqrt((double)(rightEntities.Count()));
            Array.Resize(ref rightGrids, rightEntities.Count());

            for (int y = 0; y < rowColSize; y++)
            {
                for (int x = 0; x < rowColSize; x++)
                {
                    boardSide side = boardSide.right;
                    coordinate coord = new coordinate(x, y, side);
                    int entityIndex = (y * rowColSize) + x;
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

        public BoardController() 
        {
            //OnControllerCreate();
        }

        public void OnControllerCreate()
        {
            #region Left Board Grids
            // Referencing left grid entities
            //entityType entID3 = new entityType(3);
            //entityType entID4 = new entityType(4);
            //entityType entID5 = new entityType(5);
            //entityType entID6 = new entityType(6);
            //entityType entID7 = new entityType(7);
            //entityType entID8 = new entityType(8);
            //entityType entID9 = new entityType(9);
            //entityType entID10 = new entityType(10);
            //entityType entID11 = new entityType(11);
            //lEntities = new entityType[] { entID3, entID4, entID5, entID6, entID7, entID8, entID9, entID10, entID11 };

            // Initializing left grids
            //boardGrid[] leftGrids = new boardGrid[lEntities.Count()];

            

            //lBoard = new LeftBoard(leftGrids);
            #endregion

            #region Right Board Grids
            // Referencing right grid entities
            //entityType entID12 = new entityType(12);
            //entityType entID13 = new entityType(13);
            //entityType entID14 = new entityType(14);
            //entityType entID15 = new entityType(15);
            //entityType entID16 = new entityType(16);
            //entityType entID17 = new entityType(17);
            //entityType entID18 = new entityType(18);
            //entityType entID19 = new entityType(19);
            //entityType entID20 = new entityType(20);
            //rEntities = new entityType[] { entID12, entID13, entID14, entID15, entID16, entID17, entID18, entID19, entID20 };

            // Initializing right grids
            //boardGrid[] rightGrids = new boardGrid[rEntities.Count()];

            

            //rBoard = new RightBoard(rightGrids);
            #endregion

            //for (int i = 0; i < lEntities.Count(); i++)
            //{
            //    Console.WriteLine(lEntities[i].entityID.ToString());
            //}


            //for (int i = 0; i < rEntities.Count(); i++)
            //{
            //    Console.WriteLine(rEntities[i].entityID.ToString());
            //}
        }

        public void handleTileShift(boardGrid fromGrid, boardGrid toGrid)
        {
            if (fromGrid == null) return;
            entityType fromActiveTile = fromGrid.getActiveTile();

            if (fromActiveTile != null && toGrid != null)
            {
                toGrid.handleTileMove(fromActiveTile);
                fromGrid.setActiveTile(null);

                toGrid.setGridType(fromGrid.getGridType());
                fromGrid.setGridType(0);
            }
        }

        #region Visual Aids
        public void highlightPlaceableGrids(tile tile)
        {
            //entityType[] lGrids = lBoard.GetRefGrids();
            //entityType[] rGrids = rBoard.GetRefGrids();

            

            for (int i = 0; i < leftGrids.Length; i++)
            {
                //lGrids[i].toggleHighlight(tile.getIsPlaceable(lGrids[i]));
            }

            for (int j = 0; j < rightGrids.Length; j++)
            {
                //rGrids[j].toggleHighlight(tile.getIsPlaceable(rGrids[j]));
            }
        }

        public void unhighlightAllGrids()
        {
            //entityType[] lGrids = lBoard.GetRefGrids();
            //entityType[] rGrids = rBoard.GetRefGrids();

            for (int i = 0; i < leftGrids.Length; i++)
            {
                //lGrids[i].toggleHighlight(false);
            }

            for (int j = 0; j < rightGrids.Length; j++)
            {
                //rGrids[j].toggleHighlight(false);
            }
        }
        #endregion

        public void checkBoardSymmetry()
        {
            //boardGrid[] lGrids = lBoard.GetBoardGrids();
            //boardGrid[] rGrids = rBoard.GetBoardGrids();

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

            return gridType;
        }

        private entityType getActiveTile(int entityIndex, boardSide side)
        {
            entityType entID = null;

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

            return entID;
        }

        public boardGrid[] getAllGrids() 
        {
            return leftGrids.Concat(rightGrids).ToArray();
        }
    }
}
