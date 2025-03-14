/* Start Header
*****************************************************************/
/*!
\file   Coordinate.cs
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par	harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs to get the coordinates

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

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

        public override bool Equals(object obj)
        {
            if (obj is coordinate other)
            {
                return this == other;
            }
            return false;
        }

        public override int GetHashCode()
        {
            unchecked // Allow overflow without exception
            {
                int hash = 17; // Arbitrary prime number
                hash = hash * 23 + x.GetHashCode(); // 23 is another prime number
                hash = hash * 23 + y.GetHashCode();
                hash = hash * 23 + side.GetHashCode();
                return hash;
            }
        }

    }

    public enum boardSide
    {
        left, right
    }
}
