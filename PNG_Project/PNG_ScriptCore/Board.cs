using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class board
    {
        private boardGrid[] boardGrids;
     
        public board(boardGrid[] boardGrids)
        {
            this.boardGrids = boardGrids;
        }

        public boardGrid[] getBoardGrids()
        {
            return boardGrids;
        }
    }
}
