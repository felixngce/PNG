/* Start Header
*****************************************************************/
/*!
\file   TileCracked.cs
\author Gan Kah Loke, g.kahloke, 2303193

\par	g.kahloke@digipen.edu

\date Mar 25, 2025
\brief this is cs for the tiles cracked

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
using static System.TimeZoneInfo;

namespace png
{
    internal class TileCracked : Tile
    {
        private boardGrid activeGrid;
        private bool isImpacted = false;
        private float targetScale;
        private float impactScale = 1.4f;
        private float impactDuration = 1f;
        private float elapsedTime = 0f;

        private bool isBreaking = false;
        private float accumulatedTime = 0f;
        private float breakDuration = 2f;

        public TileCracked() : base() { }
        public TileCracked(ulong entityID) : base(entityID) { }

        protected override void onCreate()
        {
            base.onCreate();
        }

        protected override void onUpdate(double dt)
        {
            base.onUpdate(dt);

            // Scaling
            if (isImpacted)
            {
                elapsedTime += (float)dt;
                float t = elapsedTime / impactDuration; // Normalize time between 0 and 1
                t = t > 1 ? 1 : t; // Clamp t to 1 to avoid overshooting

                activeGrid?.scaleGrid(targetScale, t);

                if (t >= 1) // Stop scaling when fully reached
                {
                    if (targetScale == 1f)
                    {
                        isImpacted = false;
                    }
                    targetScale = 1f;
                    elapsedTime = 0; // Reset for next scaling
                }
            }

            //// Breaking
            //if (isBreaking)
            //{
            //    colorComponentType colorClass = getComponent<colorComponentType>();
            //    colorType color = colorClass.color;

            //    accumulatedTime += (float)dt;
            //    float t = accumulatedTime / breakDuration; // Normalize time between 0 and 1
            //    t = t > 1 ? 1 : t; // Clamp t to 1 to avoid overshooting

            //    color.a = 1.0f - t;
            //    colorClass.color = color;

            //    if (t >= 1f)
            //    {
            //        color.a = 0f;
            //        colorClass.color = color;
            //        isBreaking = false;
            //    }
            //}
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
            this.activeGrid = activeGrid;

            // Scale
            xformComponentType transform = getComponent<xformComponentType>();
            xFormType tileTransform = transform.transform;
            tileTransform.scale = new vector2DType(1, 1);
            transform.transform = tileTransform;

            activeGrid.setGridType(2);
            BoardController.Instance.placeTile(activeGrid, this);
            //audioType.playSFX("TileStar");
            gridImpact();

            base.triggerEffect(activeGrid, false);

            if (grids == null) return;
        }

        private void gridImpact()
        {
            // Start scaling up
            targetScale = impactScale;
            isImpacted = true;
            elapsedTime = 0;

            // Immediately trigger scaling back to normal
            Task.Run(async () => {
                await Task.Delay((int)(impactDuration * 500)); // Halfway through the scale-up
                targetScale = 1f;  // Start scaling back down
                elapsedTime = 0;    // Reset elapsed time
            });
        }

        public void handleTileBreak()
        {
            Console.WriteLine("Cracked");
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 0.0f;
            colorClass.color = color;
        }
    }
}