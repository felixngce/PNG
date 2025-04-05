/* Start Header
*****************************************************************/
/*!
\file   TileUp.cs
\author Gan Kah Loke, g.kahloke, 2303193

\par	g.kahloke@digipen.edu

\date   Mar 10, 2025
\brief  this is cs for the tiles

Copyright (C) 2025 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class tileUp : Tile
    {
        private entityType[] refEntity = null;
        protected override void onCreate()
        {
            base.onCreate();
            getReferencedEntities(ref refEntity);
        }
        protected override void onUpdate(double dt)
        {
            base.onUpdate(dt);

            internalCall.getSceneMousePosition(out vector2DType mousePos);
            internalCall.getTextureSize(entityID, out vector2DType texSize);

            if (Utility.isAonB(mousePos, tilePos.pos, texSize.x, texSize.y))
            {
                if (inputType.isMousePressed(mouse.kMOUSE_BUTTON_LEFT))
                {
                    MakePopUpVisible();
                }
                else if (inputType.isMouseReleased(mouse.kMOUSE_BUTTON_LEFT))  
                {
                    MakePopUpInvisible();
                }
            }
            else
            {
                MakePopUpInvisible();
            }

            
        }
        private void MakePopUpVisible()
        {
            colorComponentType incomingText = refEntity[0].getComponent<colorComponentType>();
            colorComponentType incomingText1 = refEntity[1].getComponent<colorComponentType>();
            colorComponentType originalText = refEntity[2].getComponent<colorComponentType>();
            colorComponentType originalText1 = refEntity[3].getComponent<colorComponentType>();
            colorType incoming = incomingText.color;
            colorType incoming1 = incomingText1.color;
            colorType original = originalText.color;
            colorType original1 = originalText1.color;
            incoming.a = 1;
            incoming1.a = 1;
            original.a = 0;
            original1.a = 0;
            incomingText.color = incoming;
            incomingText1.color = incoming1;
            originalText.color = original;
            originalText1.color = original1;
        }

        private void MakePopUpInvisible()
        {
            colorComponentType incomingText = refEntity[0].getComponent<colorComponentType>();
            colorComponentType incomingText1 = refEntity[1].getComponent<colorComponentType>();
            colorComponentType originalText = refEntity[2].getComponent<colorComponentType>();
            colorComponentType originalText1 = refEntity[3].getComponent<colorComponentType>();
            colorType incoming = incomingText.color;
            colorType incoming1 = incomingText1.color;
            colorType original = originalText.color;
            colorType original1 = originalText1.color;
            incoming.a = 0;
            incoming1.a = 0;
            original.a = 1;
            original1.a = 1;
            incomingText.color = incoming;
            incomingText1.color = incoming1;
            originalText.color = original;
            originalText1.color = original1;
        }
        public override bool getIsPlaceable(boardGrid activeGrid)
        {
            // On Existing
            if (grids == null || activeGrid.getActiveTile() == null) return false;

            for (int i = 0; i < grids.Count(); i++)
            {
                coordinate activeGridCoord = activeGrid.getGridCoordinate();
                coordinate itrGridCoord = grids[i].getGridCoordinate();
                coordinate targetGridCoord = new coordinate(activeGridCoord.x, activeGridCoord.y + 1, activeGridCoord.side);

                // If target coord is out of bounds, it is not placeable
                if (activeGridCoord.y + 1 >= BoardController.Instance.getGridRow()) { return false; }

                // If grid above it has an active tile, it is not placeable
                if (itrGridCoord == targetGridCoord && (grids[i].getGridType() == -1 || grids[i].getActiveTile() != null)) { return false; }
            }
            return true;
        }

        protected override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
            if (grids == null) return;

            // Filter the grids to get the grid on top of it
            for (int i = 0; i < grids.Count(); i++)
            {
                coordinate activeGridCoord = activeGrid.getGridCoordinate();
                coordinate itrGridCoord = grids[i].getGridCoordinate();
                coordinate targetGridCoord = new coordinate(activeGridCoord.x, activeGridCoord.y + 1, activeGridCoord.side);

                // If iterated grid is above active grid, it means the target grid is found
                if (itrGridCoord == targetGridCoord)
                {
                    //Console.WriteLine("from grid coord: " + activeGrid.getGridCoordinate().x + "/" + activeGrid.getGridCoordinate().y);
                    //Console.WriteLine("to grid coord: " + grids[i].getGridCoordinate().x + "/" + grids[i].getGridCoordinate().y);
                    BoardController.Instance.handleTileShift(activeGrid, grids[i]);
                    break;
                }
            }
            base.triggerEffect(activeGrid, true);
        }
    }
}