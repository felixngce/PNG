/* Start Header
*****************************************************************/
/*!
\file   Tile.cs
\author Gan Kah Loke, g.kahloke, 2303193
        Harriman Yuen, harriman.yuen, 2301447

\par	g.kahloke@digipen.edu
        harriman.yuen@digipen.edu

\date Mar 10, 2025
\brief this is cs for the tiles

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
using static System.TimeZoneInfo;

namespace png
{
    public class Tile : entityType
    {
        protected positionComponentType tilePos;
        protected vector2DType oriScale;
        protected vector2DType texSize;
        protected vector2DType inventoryPos;
        protected boardGrid[] grids;
        protected bool isPressing = false; // Handle checking is mouse is held
        protected bool isDraggable = true;
        protected bool enable = true;

        protected virtual void onCreate()
        {
            tilePos = getComponent<positionComponentType>();
            oriScale = getComponent<xformComponentType>().transform.scale;
            getTextureSize(out texSize);
            inventoryPos = tilePos.pos;
        }

        protected virtual void onUpdate(double dt)
        {
            //At pause state, cant move tile
            if (gameController.Instance.getPauseMenuState() != gameController.pauseMenuStateType.kPlaying) return;

            if (!enable) return;

            // When a tile is being moved, don't allow players to place another tile until it has reached its position
            if (!isDraggable || BoardController.Instance.getIsTileMoving()) return;
            //if (UIController.Instance.restarting) return; // To change

            internalCall.getSceneMousePosition(out vector2DType mousePos);
            getGrids();

            // Check if mouse on tile
            if (isPressing || isAonB(mousePos, tilePos.pos, texSize.x, texSize.y))
            {

                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    // Play SFX
                    audioType.playSFX("TilePickUp"); // Play one shot
                    gameController.Instance.textAppear = false;
                    gameController.Instance.textDisappear = true;
                }

                if (inputType.isMouseReleased(mouse.kMOUSE_BUTTON_LEFT))
                {
                    gameController.Instance.textAppear = true;
                    gameController.Instance.textDisappear = false;
                    gameController.Instance.textDisappearUp = false;
                }

                if (inputType.isMousePressed(mouse.kMOUSE_BUTTON_LEFT) && gameController.Instance.canDragTile(entityID))
                {
                    isPressing = true;

                    // Show placeable grid hints
                    BoardController.Instance.highlightPlaceableGrids(this);

                    tilePos.pos = mousePos;
                    gameController.Instance.setDragTile(entityID);
                }
                // Check if tile on any grid
                else if (inputType.isMouseReleased(mouse.kMOUSE_BUTTON_LEFT) && isPressing)
                {
                    isPressing = false;

                    // Hide placeable grid hints
                    BoardController.Instance.unhighlightAllGrids();

                    // Handle placing tile to grid logic
                    handleTilePlacement(texSize);

                    gameController.Instance.setDragTile(0);
                }
            }
        }

        // To override on individual tiles for varying effects
        public virtual bool getIsPlaceable(boardGrid targetGrid)
        {
            return true;
        }

        public virtual void undo(boardGrid targetGrid)
        {
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 1;
            colorClass.color = color;

            //Reset the tile size
            xformComponentType transform = getComponent<xformComponentType>();
            xFormType tileTransform = transform.transform;
            tileTransform.scale = oriScale;
            transform.transform = tileTransform;

            tilePos.pos = inventoryPos;
            isPressing = false;
            isDraggable = true;
            enable = true;
        }

        public virtual void triggerEffect(boardGrid targetGrid, bool isRemovedAfterEffect) 
        {
            //Remove Entity
            //if (isRemovedAfterEffect) factoryType.removeEntity(entityID);

            //Make it invisible instead
            if (isRemovedAfterEffect)
            {
                colorComponentType colorClass = getComponent<colorComponentType>();
                colorType color = colorClass.color;
                color.a = 0;
                colorClass.color = color;
                enable = false;
            }
        }

        private void getGrids()
        {
            if (grids == null && BoardController.Instance != null)
            {
                boardGrid[] allGrids = BoardController.Instance.getAllGrids();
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
                    // Play SFX
                    audioType.playSFX("TileDrop");
                    gameController.Instance.tileUsed();
                    tilePos.pos = grids[i].getGridPos();
                    // Trigger any effect the tile has
                    moveManagerType.Instance.addMove(new moveType(this, ref grids[i]));
                    break;
                }
                else if (i == grids.Count() - 1)
                {
                    // Play SFX
                    audioType.playSFX("TileReject");

                    // Return tile to inventory box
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