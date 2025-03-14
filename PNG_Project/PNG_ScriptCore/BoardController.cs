/* Start Header
*****************************************************************/
/*!
\file   BoardController.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for control of the board.

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.IO;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;
using static System.Net.WebRequestMethods;

namespace png
{
    public class BoardController
    {

        private boardGrid[] leftGrids = Array.Empty<boardGrid>();
        private boardGrid[] rightGrids = Array.Empty<boardGrid>();
        private boardGrid[] combinedGrid = Array.Empty<boardGrid>();

        private int row, col;
        private bool isTileMoving = false; // Checks if a tile is being moved
        
        //Assume is rectangle grid 
        //Assumption of function:
        //1. All left, right, level and ref grid must be at the same size
        //2. Grid entity ID must exist in the map (doesn't need reference anymore)
        //3. Text separating left and right grid must be "Left:" and "Right:"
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

        }

        //public void SetLEntities(ref entityType[] leftEntities, int row, int col)
        //{
        //    this.row = row;
        //    this.col = col;

        //    Array.Resize(ref leftGrids, leftEntities.Count());

        //    for (int y = 0; y < row; y++)
        //    {
        //        for (int x = 0; x < col; x++)
        //        {
        //            boardSide side = boardSide.left;
        //            coordinate coord = new coordinate(x, y, side);
        //            int entityIndex = (y * col) + x;
        //            int gridType = getGridType(entityIndex, side);
        //            entityType tileEntity = getActiveTile(entityIndex, side);

        //            boardGrid grid = new boardGrid(tileEntity, coord, leftEntities[entityIndex].getComponent<positionComponentType>().pos, gridType, leftEntities[entityIndex].entityID);
        //            leftGrids[entityIndex] = grid;
        //        }
        //    }
        //}

        //public void SetREntities(ref entityType[] rightEntities, int row, int col)
        //{
        //    //int rowColSize = (int)Math.Sqrt((double)(rightEntities.Count()));
        //    Array.Resize(ref rightGrids, rightEntities.Count());

        //    for (int y = 0; y < row; y++)
        //    {
        //        for (int x = 0; x < col; x++)
        //        {
        //            boardSide side = boardSide.right;
        //            coordinate coord = new coordinate(x, y, side);
        //            int entityIndex = (y * col) + x;
        //            int gridType = getGridType(entityIndex, side);
        //            entityType tileEntity = getActiveTile(entityIndex, side);

        //            boardGrid grid = new boardGrid(tileEntity, coord, rightEntities[entityIndex].getComponent<positionComponentType>().pos, gridType, rightEntities[entityIndex].entityID);
        //            rightGrids[entityIndex] = grid;
        //        }
        //    }
        //}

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

        public void placeTile(boardGrid targetGrid, Tile tile)
        {
            targetGrid.setActiveTile(tile);
            checkBoardSymmetry();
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

            if (oppositeTile != null)
            {
                activeGrid.handleTileMove(oppositeTile);
            }
            else
            {
                activeGrid.setActiveTile(null);
            }

            activeGrid.setGridType(oppositeGridType);

            oppositeGrid.handleTileMove(activeTile);
            oppositeGrid.setGridType(activeGridType);
        }

        #region Visual Aids
        public void highlightPlaceableGrids(Tile tile)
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

        private async void TriggerCheckSequenceHighlight()
        {
            await Task.Delay(200); // Wait 0.2 seconds before checking highlight

            int noteIndex = 1;
            for (int i = 0; i < leftGrids.Count(); i++)
            {
                bool leftValid = leftGrids[i].getGridType() != -1;
                bool rightValid = rightGrids[i].getGridType() != -1;

                if (leftValid)
                {
                    await Task.Delay(50); // Wait 0.05 seconds
                    leftGrids[i].toggleHighlight(true);
                }

                if (rightValid)
                {
                    await Task.Delay(50); // Wait 0.05 seconds
                    rightGrids[i].toggleHighlight(true);
                }

                if (leftValid && rightValid)
                {
                    PlayCheckAudio(noteIndex);
                    noteIndex++;

                    // In case it becomes out of range
                    if (noteIndex > 22)
                    {
                        noteIndex = 1;
                    }
                }
            }

            await Task.Delay(800); // Wait 0.8 seconds before handling win
            gameController.Instance.handleWin();
        }
        #endregion

        public void checkBoardSymmetry()
        {
            // Every time a tile is used, it checks
            gameController.Instance.tileUsed();

            // ENSURE BOTH SIDES ARE EQUAL IN PROPORTION (e.g. 5x5 on left and right even if there are blank grids)
            for (int i = 0; i < leftGrids.Count(); i++)
            {
                //Console.WriteLine($"left grid {i}: {leftGrids[i].getGridType()}");
                //Console.WriteLine($"right grid {i}: {rightGrids[i].getGridType()}");

                int leftGridType = leftGrids[i].getGridType();
                int rightGridType = rightGrids[i].getGridType();

                if (leftGridType != rightGridType)
                {

                    // Blank grids check against no active tile (correct solve)
                    if (leftGridType == -1 && rightGridType == 0 ||
                        leftGridType == 0 && rightGridType == -1)
                    {

                     
                        continue;

                    }

                    // Blink reset button if unsolved with empty inventory slot
                    if (gameController.Instance.IsInventoryEmpty())
                    {
                        gameController.Instance.setRestartBtnGlow(true);
                    }

                    // No win
                    return;
                }
            }
            gameController.Instance.setIsChecking();
            ProgressionController.Instance.updateProgression();
            TriggerCheckSequenceHighlight();
        }

        private void PlayCheckAudio(int i)
        {
            audioType.playSFX($"Note{i}");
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

        public bool getIsTileMoving()
        {
            return isTileMoving;
        }

        public void setIsTileMoving(bool isMoving)
        {
            isTileMoving = isMoving;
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
