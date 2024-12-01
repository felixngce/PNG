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

        public static bool operator ==(coordinate c1, coordinate c2)
        {
            return c1.x == c2.x && c1.y == c2.y && c1.side == c2.side;
        }
        public static bool operator !=(coordinate c1, coordinate c2)
        {
            return !(c1 == c2);
        }
    }

    public enum boardSide
    {
        left, right
    }
}
