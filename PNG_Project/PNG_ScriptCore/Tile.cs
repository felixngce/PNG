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
        protected ulong layer;
        protected boardGrid[] grids;
        protected bool isPressing = false; // Handle checking is mouse is held
        protected bool isDraggable = true;
        protected bool isScaling = false; // For picking and dropping feedback

        private float scaleTime = 1f;
        private float elapsedTime = 0f;
        //private float startScale = 0.64f; // Store initial scale
        private float targetScale;
        protected bool enable = true;

        //0-1 default textbox
        //2-3 tile prompt
        protected entityType[] textRefEntity;

        public Tile() : base() { }
        public Tile(ulong entityID) : base(entityID) { }

        protected virtual void onCreate()
        {
            tilePos = getComponent<positionComponentType>();
            oriScale = getComponent<xformComponentType>().transform.scale;
            getTextureSize(out texSize);
            inventoryPos = tilePos.pos.position;
            layer = tilePos.pos.layer;

            getReferencedEntities(ref textRefEntity);
            releaseTextBox();
        }

        protected virtual void onUpdate(double dt)
        {
            //At pause state, cant move tile
            if (gameController.Instance.getPauseMenuState() != gameController.pauseMenuStateType.kPlaying) return;
            // at option, cant move tile
            //if (OptionsController.instance.getOptionsState() != OptionsController.optionsStateType.kPause) return;

            if (!enable) return;

            // When a tile is being moved, don't allow players to place another tile until it has reached its position
            if (!isDraggable || BoardController.Instance.getIsTileMoving()) return;
            //if (UIController.Instance.restarting) return; // To change

            internalCall.getSceneMousePosition(out vector2DType mousePos);
            getGrids();

            // Check if mouse on tile
            if (isPressing || isAonB(mousePos, tilePos.pos.position, texSize.x, texSize.y))
            {
                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    // Play SFX
                    audioType.playSFX("TilePickUp"); // Play one shot
                }

               if (inputType.isMousePressed(mouse.kMOUSE_BUTTON_LEFT) && gameController.Instance.canDragTile(entityID))
                {
                    isPressing = true;

                    //playTileAnim();
                    // Subtly enlarge tile on pick
                    scaleOnPick();

                    // Show placeable grid hints
                    BoardController.Instance.highlightPlaceableGrids(this);

                    posType tempPos = tilePos.pos;
                    tempPos.position = mousePos;
                    tempPos.layer = layer + 1;
                    tilePos.pos = tempPos;
                    gameController.Instance.setDragTile(entityID);
                    //start to use the text prompt
                    useTextBox();
                }
                // Check if tile on any grid
                else if (inputType.isMouseReleased(mouse.kMOUSE_BUTTON_LEFT) && isPressing)
                {
                    isScaling = false;

                    isPressing = false;

                    //stopTileAnim();
                    // Hide placeable grid hints
                    BoardController.Instance.unhighlightAllGrids();

                    // Handle placing tile to grid logic
                    handleTilePlacement(texSize);

                    gameController.Instance.setDragTile(0);

                    //Disable to tile prompt
                    releaseTextBox();
                }
            }

            // Scaling
            if (isScaling)
            {
                elapsedTime += (float)dt;
                float t = elapsedTime / scaleTime; // Normalize time between 0 and 1
                t = t > 1 ? 1 : t; // Clamp t to 1 to avoid overshooting

                scaleTile(t);

                if (t >= 1) // Stop scaling when fully reached
                {
                    isScaling = false;
                    elapsedTime = 0; // Reset for next scaling
                }
            }

            //Textbox
            if (gameController.Instance.defaultTextbox.isOwner(this))
            {
                for (int i = 2; i < textRefEntity.Count(); ++i)
                {
                    colorComponentType colorClass = textRefEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
                }
            }
            else if (!gameController.Instance.defaultTextbox.haveOwner())
            {
                for (int i = 0; i < 2; ++i)
                {
                    colorComponentType colorClass = textRefEntity[i].getComponent<colorComponentType>();
                    colorType color = colorClass.color;
                    color.a = 1;
                    colorClass.color = color;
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

            posType tempPos = tilePos.pos;
            tempPos.position = inventoryPos;
            tilePos.pos = tempPos;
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

        public virtual void triggerAnimator()
        {
            /// Supposed to retrieve anim component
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
                if (getIsPlaceable(grids[i]) && isAonB(tilePos.pos.position, grids[i].getGridPos(), texSize.x, texSize.y))
                {
                    // Play SFX
                    audioType.playSFX("TileDrop");
                    gameController.Instance.tileUsed();
                    posType tempPos = tilePos.pos;
                    tempPos.position = grids[i].getGridPos();
                    tempPos.layer = layer - 1;
                    tilePos.pos = tempPos;
                    // Trigger any effect the tile has
                    moveManagerType.Instance.addMove(new moveType(this, ref grids[i]));
                    break;
                }
                else if (i == grids.Count() - 1)
                {
                    // Play SFX
                    audioType.playSFX("TileReject");

                    // Reset scale to inventory/tile shelf
                    scaleOnDrop();

                    // Return tile to inventory box
                    posType tempPos = tilePos.pos;
                    tempPos.position = inventoryPos;
                    tempPos.layer = layer - 1;
                    tilePos.pos= tempPos;
                }
            }
        }

        private void scaleTile(float t)
        {
            xformComponentType transform = getComponent<xformComponentType>();
            xFormType tileTransform = transform.transform;
            float newScale = lerp(tileTransform.scale.x, targetScale, t);
            tileTransform.scale = new vector2DType(newScale, newScale);
            transform.transform = tileTransform;
        }

        // Larger-sized scale when picked up while dragging
        private void scaleOnPick()
        {
            if (isTargetScale(1.04f)) { return; }

            //startScale = getCurrentScale(); // Store current scale before scaling
            targetScale = 1.04f;
            isScaling = true;
        }

        // Smaller-sized scale when returning to inventory/tile shelf
        private void scaleOnDrop()
        {
            if (isTargetScale(0.64f)) { return; }

            //startScale = getCurrentScale(); // Store current scale before scaling
            targetScale = 0.64f;
            isScaling = true;
        }

        private float lerp(float a, float b, float t)
        {
            return a + (b - a) * t;
        }

        // Get the current tile's scale
        private float getCurrentScale()
        {
            xformComponentType transform = getComponent<xformComponentType>();
            return transform.transform.scale.x;
        }

        // Return true if the current tile scale is already the target scale
        private bool isTargetScale(float targetScale)
        {
            xformComponentType transform = getComponent<xformComponentType>();
            xFormType tileTransform = transform.transform;
            return tileTransform.scale.x == targetScale;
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

        private void useTextBox()
        {
            gameController.Instance.defaultTextbox.useTextBox(this);
            for (int i = 0; i < 2; ++i)
            {
                colorComponentType colorClass = textRefEntity[i].getComponent<colorComponentType>();
                colorType color = colorClass.color;
                color.a = 0;
                colorClass.color = color;
            }
        }

        private void releaseTextBox()
        {
            gameController.Instance.defaultTextbox.releaseTextBox();
            for (int i = 2; i < textRefEntity.Count(); ++i)
            {
                colorComponentType colorClass = textRefEntity[i].getComponent<colorComponentType>();
                colorType color = colorClass.color;
                color.a = 0;
                colorClass.color = color;
            }
        }

        private void playTileAnim()
        {
            animatorComponentType animClass = getComponent<animatorComponentType>();
            animatorType anim = animClass.animator;
            anim.toPlay = true;
            anim.controllerName = animClass.animator.controllerName;

        }

        private void stopTileAnim()
        {
            animatorComponentType animClass = getComponent<animatorComponentType>();
            animatorType anim = animClass.animator;
            anim.toPlay = false;
            anim.controllerName = animClass.animator.controllerName;
        }
    }
}