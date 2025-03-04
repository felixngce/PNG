using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class RightBoard : entityType
    {
        private boardGrid[] boardGrids = Array.Empty<boardGrid>();
        private entityType[] refGrids = Array.Empty<entityType>();

        //public RightBoard(boardGrid[] boardGrids)
        //{
        //    this.boardGrids = boardGrids;
        //}

        void onCreate()
        {
            refGrids = new entityType[getEntitiesSize()];
            getReferencedEntities(ref refGrids);
            BoardController.Instance.SetREntities(ref refGrids, GetRowColSize()[0], GetRowColSize()[1]);
        }

        void onUpdate(double dt)
        {
            
        }

        private int[] GetRowColSize()
        {
            string sceneString = sceneType.getCurrentScene();

            /// Not necessary anymore
            #region Archive
            //if (sceneString == "Game_Libra-1")
            //{
            //    return new int[] { 1, 1 };
            //}
            //else if (sceneString == "Game_Libra-2")
            //{
            //    return new int[] { 2, 2 };
            //}
            //else if (sceneString == "Game_Libra-3")
            //{
            //    return new int[] { 3, 2 };
            //}
            //else if (sceneString == "Game_Libra-4")
            //{
            //    return new int[] { 3, 3 };
            //}
            //else if (sceneString == "Game_Libra-5")
            //{
            //    return new int[] { 2, 1 };
            //}
            //else if (sceneString == "Game_Libra-6")
            //{
            //    return new int[] { 2, 3 };
            //}
            //else if (sceneString == "Game_Libra-7")
            //{
            //    return new int[] { 3, 2 };
            //}
            //else if (sceneString == "Game_Libra-8")
            //{
            //    return new int[] { 3, 3 };
            //}
            //else if (sceneString == "Game_Gemini-9")
            //{
            //    return new int[] { 2, 2 };
            //}
            #endregion

            // Default
            return new int[] { 1, 1 };
        }

        public boardGrid[] GetBoardGrids()
        {
            return boardGrids;
        }

        public entityType[] GetRefGrids()
        {
            return refGrids;
        }
    }
}
