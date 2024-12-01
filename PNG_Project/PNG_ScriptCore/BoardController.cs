using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class boardController
    {
        private entityType[] lEntities;
        private entityType[] rEntities;

        private board lBoard;
        private board rBoard;

        public static boardController instance;

        public static boardController Instance
        {
            get
            {
                if (instance == null)
                {
                    instance = new boardController();
                }
                return instance;
            }
        }

        public boardController() 
        {
            onControllerCreate();
        }

        void onControllerCreate()
        {
            #region Left Board Grids
            // Referencing left grid entities
            entityType entID3 = new entityType(3);
            entityType entID4 = new entityType(4);
            entityType entID5 = new entityType(5);
            entityType entID6 = new entityType(6);
            entityType entID7 = new entityType(7);
            entityType entID8 = new entityType(8);
            entityType entID9 = new entityType(9);
            entityType entID10 = new entityType(10);
            entityType entID11 = new entityType(11);
            lEntities = new entityType[] { entID3, entID4, entID5, entID6, entID7, entID8, entID9, entID10, entID11 };

            //// Initializing right grids
            //boardGrid[] leftGrids = new boardGrid[lEntities.Count()];

            //for (int i = 0; i < 3; i++)
            //{
            //    for (int j = 0; j < 3; j++)
            //    {
            //        boardSide side = boardSide.left;
            //        coordinate coord = new coordinate(i, j, side);
            //        int entityIndex = (i * 3) + j;
            //        int gridType = GetGridType(entityIndex, side);

            //        boardGrid grid = new boardGrid(coord, lEntities[entityIndex].getComponent<positionComponentType>().pos, gridType);
            //        leftGrids[entityIndex] = grid;
            //    }
            //}

            //lBoard = new board(leftGrids);
            #endregion

            #region Right Board Grids
            // Referencing right grid entities
            entityType entID12 = new entityType(12);
            entityType entID13 = new entityType(13);
            entityType entID14 = new entityType(14);
            entityType entID15 = new entityType(15);
            entityType entID16 = new entityType(16);
            entityType entID17 = new entityType(17);
            entityType entID18 = new entityType(18);
            entityType entID19 = new entityType(19);
            entityType entID20 = new entityType(20);
            rEntities = new entityType[] { entID12, entID13, entID14, entID15, entID16, entID17, entID18, entID19, entID20 };

            //// Initializing right grids
            //boardGrid[] rightGrids = new boardGrid[rEntities.Count()];

            //for (int i = 0; i < 3; i++)
            //{
            //    for (int j = 0; j < 3; j++)
            //    {
            //        boardSide side = boardSide.left;
            //        coordinate coord = new coordinate(i, j, side);
            //        int entityIndex = (i * 3) + j;
            //        int gridType = GetGridType(entityIndex, side);

            //        boardGrid grid = new boardGrid(coord, lEntities[entityIndex].getComponent<positionComponentType>().pos, gridType);
            //        rightGrids[entityIndex] = grid;
            //    }
            //}

            //rBoard = new board(rightGrids);
            #endregion

            for (int i = 0; i < lEntities.Count(); i++)
            {
                Console.WriteLine(lEntities[i].entityID.ToString());
            }


            for (int i = 0; i < rEntities.Count(); i++)
            {
                Console.WriteLine(rEntities[i].entityID.ToString());
            }
        }

        private int GetGridType(int entityIndex, boardSide side)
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

        public boardGrid[] GetAllGrids() 
        {
            return lBoard.getBoardGrids().Concat(rBoard.getBoardGrids()).ToArray();
        }
    }
}
