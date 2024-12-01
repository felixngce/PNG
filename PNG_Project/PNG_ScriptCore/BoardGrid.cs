using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class boardGrid
    {

        
        private positionComponentType gridPos;
        private int gridType; //0 = empty, 1 = Star, 2 = Arrow
        private coordinate coord;

        //void onCreate()
        //{
        //    gridPos = getComponent<positionComponentType>();
        //    setGridPosition(new coordinate(0, 0, boardSide.left), new vector2DType(0, 0));
        //}

        //void onUpdate(double dt)
        //{

        //}

        //public void setGridPosition(coordinate coord, vector2DType gridPos)
        //{
        //    // Keep a reference to the positional variables
        //    this.coord = coord;

        //    // Calculate positions
        //    float gridXPos = coord.x * gridPos.x;
        //    float gridYPos = coord.y * gridPos.y;

        //    // Set size and position of grids
        //    this.gridPos.pos = new vector2DType(gridXPos, gridYPos);
        //}
    }
}
