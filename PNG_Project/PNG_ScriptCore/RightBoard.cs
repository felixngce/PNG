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
            BoardController.Instance.SetREntities(ref refGrids);
        }

        void onUpdate(double dt)
        {
            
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
