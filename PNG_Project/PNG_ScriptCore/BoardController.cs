using System;
using System.IO;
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

        private boardGrid[] leftGrids = Array.Empty<boardGrid>();
        private boardGrid[] rightGrids = Array.Empty<boardGrid>();
        private boardGrid[] combinedGrid = Array.Empty<boardGrid>();

        private int row, col;
        
        //Assume is rectangle grid 
        //Assumption of function:
        //1. All left, right, level and ref grid must be at the same size
        //2. Grid entity ID must exist in the map (doesnt need reference anymore)
        //3. Text seperating left and right grid must be "Left:" and "Right:"
        //4. File exist at both of the file
        public void initializeGrids(string levelName)
        {
            
            string levelFilePath = "../Extern/Scripts/Level/" + levelName + ".txt";
            string refFilePath = "../Extern/Scripts/Reference/" + levelName + ".txt";

            bool readLeft = true;

            List<List<int>> leftLevelData = new List<List<int>>();
            List<List<int>> rightLevelData = new List<List<int>>();
            List<List<int>> leftRefData = new List<List<int>>();
            List<List<int>> rightRefData = new List<List<int>>();

            //Read both level and reference file
            using (StreamReader levelStream = new StreamReader(levelFilePath))
            using (StreamReader refStream = new StreamReader(refFilePath))
            {
                string levelLine;
                string refline;
                while ((levelLine = levelStream.ReadLine()) != null && (refline = refStream.ReadLine()) != null)
                {
                    if (levelLine.Trim() == "Left:")
                    {
                        readLeft = true;
                        continue;
                    }
                    else if (levelLine.Trim() == "Right:")
                    {
                        readLeft = false;
                        continue;
                    }
                    //Split the line into numbers
                    string[] levelDataInStr = levelLine.Split(' ');
                    string[] refDataInStr = refline.Split(' ');
                    //continue if not number
                    if (!int.TryParse(levelDataInStr[0], out int num1) || !int.TryParse(refDataInStr[0], out int num2)) continue;

                    List<int> curLevelRow = new List<int>();
                    List<int> curRefRow = new List<int>();
                    for (int i = 0; i < levelDataInStr.Count(); i++)
                    {
                        curLevelRow.Add(int.Parse(levelDataInStr[i]));
                        curRefRow.Add(int.Parse(refDataInStr[i]));
                    }
                    if (readLeft)
                    {
                        leftLevelData.Add(curLevelRow);
                        leftRefData.Add(curRefRow);
                    }
                    else
                    {
                        curLevelRow.Reverse();
                        curRefRow.Reverse();
                        
                        rightLevelData.Add(curLevelRow);
                        rightRefData.Add(curRefRow);
                    }
                }
            }

            this.row = leftLevelData.Count();
            this.col = leftLevelData[0].Count();

            Array.Resize(ref leftGrids, row * col);
            Array.Resize(ref rightGrids, row * col);

            for (int y = leftLevelData.Count() - 1; y >= 0; y--)
            {
                for (int x = 0; x < leftLevelData[0].Count(); x++)
                {
                    int entityIndex = ((leftLevelData.Count() - 1 - y) * col) + x;
                    boardGrid grid;
                    boardSide side = boardSide.left;
                    coordinate coord = new coordinate(x, leftLevelData.Count() - 1 - y, side);
                    if (leftLevelData[y][x] == -1)
                    {
                        //Create a placeholder grid with the gridtype of -1(non-exist)
                        grid = new boardGrid(null, coord, new vector2DType(), -1, 0);
                    }
                    else
                    {
                        //Set the gridtype to exist but empty (0), or exist with tile(1)
                        int gridType = leftLevelData[y][x] == 0 || leftLevelData[y][x] == 1 ? leftLevelData[y][x] : 1;
                        entityType gridEntity = new entityType((ulong)leftRefData[y][x]);
                        entityType tileEntity = gridType == 1 ? new entityType((ulong)leftLevelData[y][x]) : null;
                        grid = new boardGrid(tileEntity, coord, gridEntity.getComponent<positionComponentType>().pos, gridType, gridEntity.entityID);
                    }

                    leftGrids[entityIndex] = grid;
                }
            }

            for (int y = rightLevelData.Count() - 1; y >= 0; y--)
            {
                for (int x = 0; x < rightLevelData[0].Count(); x++)
                {
                    int entityIndex = ((rightLevelData.Count() - 1 - y) * col) + x;
                    boardGrid grid;
                    boardSide side = boardSide.right;
                    coordinate coord = new coordinate(x, rightLevelData.Count() - 1 - y, side);
                    if (rightLevelData[y][x] == -1)
                    {
                        //Create a placeholder grid with the gridtype of -1(non-exist)
                        grid = new boardGrid(null, coord, new vector2DType(), -1, 0);
                    }
                    else
                    {
                        //Set the gridtype to exist but empty (0), or exist with tile(1)
                        int gridType = rightLevelData[y][x] == 0 || rightLevelData[y][x] == 1 ? rightLevelData[y][x] : 1;
                        entityType gridEntity = new entityType((ulong)rightRefData[y][x]);
                        entityType tileEntity = gridType == 1 ? new entityType((ulong)rightLevelData[y][x]) : null;
                        grid = new boardGrid(tileEntity, coord, gridEntity.getComponent<positionComponentType>().pos, gridType, gridEntity.entityID);
                    }

                    rightGrids[entityIndex] = grid;
                }
            }
            Console.WriteLine("New Left Function");
            for (int i = 0; i < leftGrids.Count(); ++i)
            {
                ulong tileEntityID = leftGrids[i].getActiveTile() == null ? 0 : leftGrids[i].getActiveTile().entityID;

                Console.WriteLine($"Active Tile ID: {tileEntityID} " +
                                  $"Coord: {leftGrids[i].getGridCoordinate().side}, {leftGrids[i].getGridCoordinate().x}, {leftGrids[i].getGridCoordinate().y} " +
                                  $"GridPos: {leftGrids[i].getGridPos().x}, {leftGrids[i].getGridPos().y} " +
                                  $"gridType{leftGrids[i].getGridType()} " +
                                  $"EntityID {leftGrids[i].entityID} ");
            }
            Console.WriteLine("New Right Function");
            for (int i = 0; i < rightGrids.Count(); ++i)
            {
                ulong tileEntityID = rightGrids[i].getActiveTile() == null ? 0 : rightGrids[i].getActiveTile().entityID;

                Console.WriteLine($"Active Tile ID: {tileEntityID} " +
                                  $"Coord: {rightGrids[i].getGridCoordinate().side}, {rightGrids[i].getGridCoordinate().x}, {rightGrids[i].getGridCoordinate().y} " +
                                  $"GridPos: {rightGrids[i].getGridPos().x}, {rightGrids[i].getGridPos().y} " +
                                  $"gridType{rightGrids[i].getGridType()} " +
                                  $"EntityID {rightGrids[i].entityID} ");
            }

        }

        public void SetLEntities(ref entityType[] leftEntities, int row, int col)
        {
            this.row = row;
            this.col = col;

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
                    leftGrids[entityIndex] = grid;
                }
            }

            Console.WriteLine("Old Left Function");
            for (int i = 0; i < leftGrids.Count(); ++i)
            {
                ulong tileEntityID = leftGrids[i].getActiveTile() == null ? 0 : leftGrids[i].getActiveTile().entityID;

                Console.WriteLine($"Active Tile ID: {tileEntityID} " +
                                  $"Coord: {leftGrids[i].getGridCoordinate().side}, {leftGrids[i].getGridCoordinate().x}, {leftGrids[i].getGridCoordinate().y} " +
                                  $"GridPos: {leftGrids[i].getGridPos().x}, {leftGrids[i].getGridPos().y} " +
                                  $"gridType: {leftGrids[i].getGridType()} " +
                                  $"EntityID: {leftGrids[i].entityID} ");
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
                    rightGrids[entityIndex] = grid;
                }
            }

            Console.WriteLine("Old Right Function");
            for (int i = 0; i < rightGrids.Count(); ++i)
            {
                ulong tileEntityID = rightGrids[i].getActiveTile() == null ? 0 : rightGrids[i].getActiveTile().entityID;

                Console.WriteLine($"Active Tile ID: {tileEntityID} " +
                                  $"Coord: {rightGrids[i].getGridCoordinate().side}, {rightGrids[i].getGridCoordinate().x}, {rightGrids[i].getGridCoordinate().y} " +
                                  $"GridPos: {rightGrids[i].getGridPos().x}, {rightGrids[i].getGridPos().y} " +
                                  $"gridType{rightGrids[i].getGridType()} " +
                                  $"EntityID {rightGrids[i].entityID} ");
            }
        }

        private static BoardController instance;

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

        public void handleTileSwap(boardGrid activeGrid, boardGrid oppositeGrid)
        {
            if (activeGrid == null || oppositeGrid == null) return;
            entityType activeTile = activeGrid.getActiveTile();
            entityType oppositeTile = oppositeGrid.getActiveTile();
            int activeGridType = activeGrid.getGridType();
            int oppositeGridType = oppositeGrid.getGridType();

            audioType.playSFX("TileShortPush"); // Change to swap SFX?

            activeGrid.setActiveTile(oppositeTile);
            activeGrid.setGridType(oppositeGridType);
            oppositeGrid.handleTileMove(activeTile);
            oppositeGrid.setGridType(activeGridType);
        }

        #region Visual Aids
        public void highlightPlaceableGrids(tile tile)
        {
            for (int i = 0; i < leftGrids.Length; i++)
            {
                if (leftGrids[i].getGridType() == -1)
                {
                    continue;
                }
                leftGrids[i].toggleHighlight(tile.getIsPlaceable(leftGrids[i]));
            }

            for (int j = 0; j < rightGrids.Length; j++)
            {
                if (rightGrids[j].getGridType() == -1)
                {
                    continue;
                }
                rightGrids[j].toggleHighlight(tile.getIsPlaceable(rightGrids[j]));
            }
        }

        public void unhighlightAllGrids()
        {
            for (int i = 0; i < leftGrids.Length; i++)
            {
                if (leftGrids[i].getGridType() == -1)
                {
                    continue;
                }
                leftGrids[i].toggleHighlight(false);
            }

            for (int j = 0; j < rightGrids.Length; j++)
            {
                if (rightGrids[j].getGridType() == -1)
                {
                    continue;
                }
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

            /// Not necessary anymore
            #region Archive
            //if (sceneString == "Game_Libra-1")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                gridType = 0;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-2")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 3:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-3")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //                gridType = 1;
            //                break;
            //            case 5:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //                gridType = 1;
            //                break;
            //            case 2:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-4")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 2:
            //            case 6:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 4:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-5")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-6")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //            case 3:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 3:
            //            case 4:
            //            case 5:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-7")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 2:
            //            case 3:
            //            case 4:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //            case 2:
            //            case 5:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-8")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //            case 5:
            //            case 6:
            //            case 7:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //            case 2:
            //            case 4:
            //            case 6:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Gemini-1")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //            case 2:
            //                gridType = 1;
            //                break;
            //            default:
            //                gridType = 0;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            #endregion

            return gridType;
        }

        private entityType getActiveTile(int entityIndex, boardSide side)
        {
            entityType entID = null;

            string sceneString = sceneType.getCurrentScene();

            /// Not necessary anymore
            #region Archive
            //if (sceneString == "Game_Libra-1")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                entID = new entityType(6);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //    }
            //}
            //else if (sceneString == "Game_Libra-2")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 3:
            //                entID = new entityType(6);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                entID = new entityType(22);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-3")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //                entID = new entityType(17);
            //                break;
            //            case 5:
            //                entID = new entityType(18);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //                entID = new entityType(20);
            //                break;
            //            case 2:
            //                entID = new entityType(31);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-4")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 2:
            //                entID = new entityType(25);
            //                break;
            //            case 6:
            //                entID = new entityType(26);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 4:
            //                entID = new entityType(27);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-5")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //                entID = new entityType(6);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                entID = new entityType(18);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-6")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //                entID = new entityType(18);
            //                break;
            //            case 3:
            //                entID = new entityType(19);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 3:
            //                entID = new entityType(20);
            //                break;
            //            case 4:
            //                entID = new entityType(21);
            //                break;
            //            case 5:
            //                entID = new entityType(22);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-7")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 2:
            //                entID = new entityType(17);
            //                break;
            //            case 3:
            //                entID = new entityType(18);
            //                break;
            //            case 4:
            //                entID = new entityType(20);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                entID = new entityType(29);
            //                break;
            //            case 2:
            //                entID = new entityType(30);
            //                break;
            //            case 5:
            //                entID = new entityType(31);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Libra-8")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            case 1:
            //                entID = new entityType(25);
            //                break;
            //            case 5:
            //                entID = new entityType(26);
            //                break;
            //            case 6:
            //                entID = new entityType(27);
            //                break;
            //            case 7:
            //                entID = new entityType(28);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                entID = new entityType(29);
            //                break;
            //            case 2:
            //                entID = new entityType(30);
            //                break;
            //            case 4:
            //                entID = new entityType(31);
            //                break;
            //            case 6:
            //                entID = new entityType(32);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            //else if (sceneString == "Game_Gemini-1")
            //{
            //    if (side == boardSide.left)
            //    {
            //        #region Left Grid Types
            //        switch (entityIndex)
            //        {
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //    else
            //    {
            //        #region Right Grid Types
            //        switch (entityIndex)
            //        {
            //            case 0:
            //                entID = new entityType(22);
            //                break;
            //            case 2:
            //                entID = new entityType(6);
            //                break;
            //            default:
            //                entID = null;
            //                break;
            //        }
            //        #endregion
            //    }
            //}
            #endregion

            return entID;
        }

        public boardGrid[] getAllGrids() 
        {
            return leftGrids.Concat(rightGrids).ToArray();
        }

        public int getGridRow()
        {
            return row;
        }

        public int getGridCol()
        {
            return col;
        }

        public boardGrid getOppositeGrid(boardGrid boardGrid)
        {
            coordinate originalCoord = boardGrid.getGridCoordinate();
            originalCoord.side = originalCoord.side == boardSide.left ? boardSide.right : boardSide.left;

            if (originalCoord.side == boardSide.left) // left board
            {
                for (int i = 0; i < leftGrids.Length; i++)
                {
                    if (leftGrids[i].getGridCoordinate() == originalCoord)
                    {
                        Console.WriteLine(leftGrids[i].getGridCoordinate().x);
                        Console.WriteLine(leftGrids[i].getGridCoordinate().y);
                        return leftGrids[i];
                    }
                }
            }
            else // right board
            {
                for (int i = 0; i < rightGrids.Length; i++)
                {
                    if (rightGrids[i].getGridCoordinate() == originalCoord)
                    {
                        Console.WriteLine(rightGrids[i].getGridCoordinate().x);
                        Console.WriteLine(rightGrids[i].getGridCoordinate().y);
                        return rightGrids[i];
                    }
                }
            }
            return null;
        }
    }
}
