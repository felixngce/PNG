using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class tile : entityType
    {
        protected positionComponentType tilePos;
        protected vector2DType inventoryPos;
        protected boardGrid[] grids;


        protected virtual void onCreate()
        {
            tilePos = getComponent<positionComponentType>();
            inventoryPos = tilePos.pos;
        }

        protected virtual void onUpdate(double dt)
        {
            internalCall.getSceneMousePosition(out vector2DType mousePos);
            internalCall.getTextureSize(entityID, out vector2DType texSize);
            
            // Check if mouse on tile
            if (isAonB(mousePos, tilePos.pos, texSize.x, texSize.y))
            {
                if (inputType.isMousePressed(0) && gameController.Instance.canDragTile(entityID))
                {
                    Console.WriteLine(gameController.Instance.getIsWin());
                    //Console.WriteLine("Pressed");
                    tilePos.pos = mousePos;
                    gameController.Instance.setDragTile(entityID);
                }
                // Check if tile on any grid
                else if (inputType.isMouseReleased(0))
                {
                    //Console.WriteLine("Released");
                    getGrids();

                    // Handle placing tile to grid logic
                    handleTilePlacement(texSize);

                    gameController.Instance.setDragTile(0);
                }
            }
        }

        // To override on individual tiles for varying effects
        protected virtual bool getIsPlaceable(boardGrid targetGrid)
        {
            return true;
        }

        protected virtual void triggerEffect(boardGrid targetGrid) 
        {
            //To Kah Loke: To change/access component data, need to use the get/set function within the component like below

            //textureComponentType tileTex = getComponent<textureComponentType>(); //Get the Component
            //textureType newTex = tileTex.texture; //Get the type within the component -> to use the get/set function
            //newTex.textureName = "Tile_White_Star"; //make changes
            //tileTex.texture = newTex;//pass it back
            factoryType.removeEntity(entityID);
            boardController.instance.checkBoardSymmetry();
            audioType.playSFX("Mini-Level-Starting-Breath_1");
        }

        private void getGrids()
        {
            if (grids == null && boardController.Instance != null)
            {
                boardGrid[] allGrids = boardController.Instance.getAllGrids();
                //Console.WriteLine(allGrids.Count());
                grids = new boardGrid[allGrids.Count()];
                grids = allGrids;
            }
        }

        private void handleTilePlacement(vector2DType texSize)
        {
            for (int i = 0; i < grids.Count(); i++)
            {
                if (getIsPlaceable(grids[i]) && isAonB(tilePos.pos, grids[i].getGridPos(), texSize.x, texSize.y))
                {
                    tilePos.pos = grids[i].getGridPos();
                    //Console.WriteLine("Placed grid coord: " + grids[i].getGridCoordinate().x + "/" + grids[i].getGridCoordinate().y);
                    // Trigger any effect the tile has
                    triggerEffect(grids[i]);
                    break;
                }
                else if (i == grids.Count() - 1)
                {
                    tilePos.pos = inventoryPos;
                }
            }
        }

        protected bool isAonB(vector2DType aPos, vector2DType bPos, float gridWidth, float gridHeight)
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
    }
}