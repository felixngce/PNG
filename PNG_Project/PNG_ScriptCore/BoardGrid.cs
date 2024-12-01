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
        private coordinate coord;
        private vector2DType gridPos;
        private int gridType; //0 = empty, 1 = Star, 2 = Arrow

        public boardGrid(coordinate coord, vector2DType gridPos, int gridType)
        {
            this.coord = coord;
            this.gridPos = gridPos;
            this.gridType = gridType;
        }

        public void handleTileMove()
        {

        }

        public coordinate getGridCoordinate() 
        {
            return coord; 
        }

        public vector2DType getGridPos()
        {
            return gridPos;
        }

        public int getGridType()
        {
            return gridType;
        }
    }
}
