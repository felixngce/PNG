using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class LeftBoard : entityType
    {
        private boardGrid[] boardGrids = Array.Empty<boardGrid>();
        private entityType[] refGrids = Array.Empty<entityType>();

        //public LeftBoard(boardGrid[] boardGrids)
        //{
        //    this.boardGrids = boardGrids;
        //}

        public void onCreate()
        {
            refGrids = new entityType[getEntitiesSize()];
            getReferencedEntities(ref refGrids);
            BoardController.Instance.SetLEntities(ref refGrids);
        }

        public void onUpdate(double dt)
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
