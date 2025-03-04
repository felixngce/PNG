using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class boardGrid : entityType
    {
        void onCreate()
        {

        }

        void onUpdate(double dt)
        {

        }

        private entityType activeTileEntity;
        private coordinate coord;
        private vector2DType gridPos;
        private int gridType; //-1 = invalid(Non-exist), 0 = empty, 1 = Star, 2 = Arrow

        public boardGrid(entityType activeTileEntity, coordinate coord, vector2DType gridPos, int gridType, ulong entityID) : base(entityID)
        {
            this.activeTileEntity = activeTileEntity;
            this.coord = coord;
            this.gridPos = gridPos;
            this.gridType = gridType;
        }

        public void handleTileMove(entityType tileEntity)
        {
            positionComponentType tilePos = tileEntity.getComponent<positionComponentType>();
            tilePos.pos = gridPos;
            //Console.WriteLine(coord.x + "/" + coord.y);
            activeTileEntity = tileEntity;
        }

        public void toggleHighlight(bool isHighlight)
        {
            textureComponentType tileTex = getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Grid_Glow" : "Grid_Empty";
            tileTex.texture = newTex;
        }

        public entityType getActiveTile()
        {
            return activeTileEntity;
        }

        public void setActiveTile(entityType activeTileEntity)
        {
            this.activeTileEntity = activeTileEntity;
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

        public void setGridType(int gridType)
        {
            this.gridType = gridType;
        }
    }
}
