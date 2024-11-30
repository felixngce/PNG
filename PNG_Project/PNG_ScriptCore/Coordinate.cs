using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public struct coordinate
    {
        public int x;
        public int y;
        public boardSide side;

        public coordinate(int X, int Y, boardSide Side) { this.x = X; this.y = Y; this.side = Side; }
    }

    public enum boardSide
    {
        left, right
    }
}
