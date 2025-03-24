/* Start Header
*****************************************************************/
/*!
\file   BoardGrid.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the board grid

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
    public class boardGrid : entityType
    {
        private positionComponentType gridPosVec;

        void onCreate()
        {
            gridPosVec = getComponent<positionComponentType>();
        }

        void onUpdate(double dt)
        {
            internalCall.getSceneMousePosition(out vector2DType mousePos);
            internalCall.getTextureSize(entityID, out vector2DType textureSize);

            //Check for hover on grid when player is not dragging a tile
            if (/*!gameController.Instance.getIsDragTile() &&
                !gameController.Instance.getIsChecking() &&*/
                isAonB(mousePos, gridPosVec.pos, textureSize.x, textureSize.y))
            {
                Console.WriteLine("WEEE");
                toggleHighlight(true);
                boardGrid oppGrid = BoardController.Instance.getOppositeGrid(this);
                oppGrid?.toggleHighlight(true);
            }
            else
            {
                toggleHighlight(false);
                boardGrid oppGrid = BoardController.Instance.getOppositeGrid(this);
                oppGrid?.toggleHighlight(false);
            }
        }

        private bool isAonB(vector2DType aPos, vector2DType bPos, float gridWidth, float gridHeight)
        {
            float halfGridWidth = gridWidth / 2;
            float halfGridHeight = gridHeight / 2;
            if (bPos.x > aPos.x - halfGridWidth &&
                bPos.x < aPos.x + halfGridWidth &&
                bPos.y > aPos.y - halfGridHeight &&
                bPos.y < aPos.y + halfGridHeight)
            {
                return true;
            }
            else
            {
                return false;
            }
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
            StartSmoothMovement(tileEntity, tilePos.pos, gridPos, 0.1); // Adjust move speed if needed

            //Console.WriteLine(coord.x + "/" + coord.y);
        }

        private async void StartSmoothMovement(entityType tileEntity, vector2DType startPos, vector2DType targetPos, double duration)
        {
            positionComponentType tilePos = tileEntity.getComponent<positionComponentType>();
            double elapsedTime = 0;
            int frameRate = 60;  // Approximate number of updates per second
            double frameTime = 1.0 / frameRate;  // Time per frame

            BoardController.Instance.setIsTileMoving(true);
            while (elapsedTime < duration)
            {
                double t = elapsedTime / duration;  // Normalized time (0 to 1)
                tilePos.pos = Lerp(startPos, targetPos, t);

                await Task.Delay((int)(frameTime * 1000));  // Wait for the next frame
                elapsedTime += frameTime;
            }

            tilePos.pos = targetPos;  // Ensure the final position is exact
            activeTileEntity = tileEntity;
            BoardController.Instance.setIsTileMoving(false);
            BoardController.Instance.checkBoardSymmetry();
        }

        private vector2DType Lerp(vector2DType start, vector2DType end, double t)
        {
            return new vector2DType(
                (float)(start.x + (end.x - start.x) * t),
                (float)(start.y + (end.y - start.y) * t)
            );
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
