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
        private entityType activeTileEntity;
        private coordinate coord;
        private vector2DType gridVec;
        private float moveDuration = 0.5f;
        private int gridType; // -1 = invalid, 0 = empty, 1 = Star, 2 = Cracked
        private ulong oriLayer;

        public boardGrid(entityType activeTileEntity, coordinate coord, vector2DType gridPos, int gridType, ulong entityID) : base(entityID)
        {
            this.activeTileEntity = activeTileEntity;
            this.coord = coord;
            this.gridVec = gridPos;
            this.gridType = gridType;
            oriLayer = getComponent<positionComponentType>().pos.layer;
        }

        public void handleTileMove(entityType tileEntity, bool disapeearingAfterMove)
        {
            positionComponentType tilePos = tileEntity.getComponent<positionComponentType>();
            startSmoothMovement(tileEntity, tilePos.pos.position, gridVec, moveDuration, disapeearingAfterMove);
        }

        private async void startSmoothMovement(entityType tileEntity, vector2DType startVec, vector2DType targetVec, double duration, bool disapeearingAfterMove)
        {


            //Add animator component here

            positionComponentType tilePos = tileEntity.getComponent<positionComponentType>();
            double elapsedTime = 0;
            int frameRate = 60;
            double frameTime = 1.0 / frameRate;

            BoardController.Instance.setIsTileMoving(true);

            posType tempPos = tilePos.pos;
            while (elapsedTime < duration)
            {
                double t = elapsedTime / duration;
                t = easeOutExpo((float)t); // Custom easing
                tempPos.position = lerp(startVec, targetVec, (float)t);
                tilePos.pos = tempPos;

                await Task.Delay((int)(frameTime * 1000));
                elapsedTime += frameTime;
            }

            tempPos.position = targetVec;
            tilePos.pos = tempPos;
            setActiveTile(tileEntity);
            BoardController.Instance.setIsTileMoving(false);

            // Handle cracked tile
            if (disapeearingAfterMove)
            {
                //handleTileCracked();//?



                TileCracked t = activeTileEntity as TileCracked;
                if (t != null)
                {


                    animatorComponentType tileAnimator = tileEntity.getComponent<animatorComponentType>();
                    animatorType tempAnimator = tileAnimator.animator;

                    tempAnimator.controllerName = tileAnimator.animator.controllerName;
                    Console.WriteLine(tempAnimator.controllerName);
                    tempAnimator.toPlay = true;
                    Console.WriteLine(tempAnimator.toPlay);

                    tileAnimator.animator = tempAnimator;

                    //spritesheet.hasEnded
                    //while (true){
                    //  if (hasEnded)
                    //  destroy;
                    // break;
                    //}
                    await Task.Yield(); // Yield control to allow C++ update()

                    // Now safely access component
                    var tileSpriteSheet = tileEntity.getComponent<spriteSheetComponentType>();
                    Console.WriteLine("Tile sprite sheet component is valid.");
                    //spriteSheetComponentType tileSpriteSheet = tileEntity.getComponent<spriteSheetComponentType>();
                    if (tileSpriteSheet != null && tileAnimator != null)
                    {
                        // Wait for the animation to finish
                        while (tileSpriteSheet.spriteSheet.hasEnded == false)
                        {

                            // Re-fetch the component to ensure it's still valid
                            if (tileSpriteSheet == null)
                            {
                                Console.WriteLine("Component invalid, skip");
                                return;
                            }
                            //tileSpriteSheet = tileEntity.getComponent<spriteSheetComponentType>();

                            // If the component is no longer valid (e.g., removed or invalid), exit the loop
                            if (tileSpriteSheet == null) break;
                            if (tileSpriteSheet.spriteSheet.hasEnded) break;
                            await Task.Delay(160);

                            // Wait for 100 ms before checking again
                        }

                        // If the animation finished, proceed with breaking the tile and removing it
                        t.breakTile();

                        // Remove tile and reset grid
                        setActiveTile(null);
                        setGridType(0);
                    }
                    else
                    {  
                        // Handle the case where the compone nt is null (invalid)
                        Console.WriteLine("Tile sprite sheet component is invalid.");
                    }
                    //Add animator component here
                    // Add spritesheet type
                }
            }

            BoardController.Instance.checkBoardSymmetry();
        }

        public void handleTileCracked()
        {
            TileCracked t = activeTileEntity as TileCracked;
            if (t != null)
            {
                //Merge Move
                moveManagerType.Instance.mergeCracked(this);
                t.breakTile();

                // Remove tile
                setActiveTile(null);
                setGridType(0);
            }
        }
        public void undoTileCracked(TileCracked tile)
        {
            setGridType(2);
            setActiveTile(tile);
            tile.reverseBreakTile();
        }

        public void scaleGrid(float targetScale, float t)
        {
            xformComponentType transform = getComponent<xformComponentType>();
            xFormType gridTransform = transform.transform;
            float newScale = lerp(gridTransform.scale.x, targetScale, t);
            gridTransform.scale = new vector2DType(newScale, newScale);
            transform.transform = gridTransform;
        }
        private float lerp(float a, float b, float t)
        {
            return a + (b - a) * t;
        }

        private vector2DType lerp(vector2DType start, vector2DType end, float t)
        {
            return new vector2DType(
                start.x + (end.x - start.x) * t,
                start.y + (end.y - start.y) * t
            );
        }

        private float easeOutExpo(float t)
        {
            return (t >= 1) ? 1 : (1 - (float)Math.Pow(2, -10 * t));
        }

        public void toggleHighlight(bool isHighlight)
        {
            textureComponentType tileTex = getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = isHighlight ? "Grid_Glow" : "Grid_Empty";
            tileTex.texture = newTex;

            positionComponentType tilePos = getComponent<positionComponentType>();
            posType tempPos = tilePos.pos;
            tempPos.layer = isHighlight ? oriLayer + 2 : oriLayer;
            tilePos.pos = tempPos;
        }

        public entityType getActiveTile()
        {
            return activeTileEntity;
        }

        public void setActiveTile(entityType activeTileEntity)
        {
            this.activeTileEntity = null;
            this.activeTileEntity = activeTileEntity;
        }

        public coordinate getGridCoordinate()
        {
            return coord;
        }

        public vector2DType getGridPos()
        {
            return gridVec;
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
