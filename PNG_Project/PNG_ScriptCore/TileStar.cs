/* Start Header
*****************************************************************/
/*!
\file   TileStar.cs
\author Gan Kah Loke, g.kahloke, 2303193

\par	g.kahloke@digipen.edu

\date Mar 10, 2025
\brief this is cs for the tiles star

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
    internal class TileStar : Tile
    {
        protected override void onCreate()
        {
            base.onCreate();
        }

        protected override void onUpdate(double dt)
        {
            base.onUpdate(dt);
        }

        public override bool getIsPlaceable(boardGrid activeGrid)
        {
            // On Empty
            if (grids == null || activeGrid.getActiveTile() != null) { return false; }
            return true;
        }

        public override void undo(boardGrid targetGrid)
        {
            base.undo(targetGrid);
            Console.WriteLine($"{targetGrid.getGridCoordinate().x}, {targetGrid.getGridCoordinate().y}, {targetGrid.getGridCoordinate().side}");
            Console.WriteLine($"Grid before Type: {targetGrid.getGridType()}");
            targetGrid.setGridType(0);
            targetGrid.setActiveTile(null);
            Console.WriteLine($"Grid Type: {targetGrid.getGridType()}");
        }

        public override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
            isDraggable = false;

            // Scale
            xformComponentType transform = getComponent<xformComponentType>();
            xFormType tileTransform = transform.transform;
            tileTransform.scale = new vector2DType(1, 1);
            transform.transform = tileTransform;

            activeGrid.setGridType(1);
            BoardController.Instance.placeTile(activeGrid, this);
            audioType.playSFX("TileStar");
            base.triggerEffect(activeGrid, false);
        }
    }
}
