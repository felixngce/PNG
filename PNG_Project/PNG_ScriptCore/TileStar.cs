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

        protected override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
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
