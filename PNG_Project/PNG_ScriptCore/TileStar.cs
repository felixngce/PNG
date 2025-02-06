using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal class TileStar : tile
    {
        protected override void onCreate()
        {
            gridType = 1;
            base.onCreate();
        }

        protected override void onUpdate(double dt)
        {
            base.onUpdate(dt);
        }

        public override bool getIsPlaceable(boardGrid activeGrid)
        {
            if (grids == null || activeGrid.getActiveTile() != null) return false;
            return true;
        }

        protected override void triggerEffect(boardGrid activeGrid, bool isRemovedAfterEffect)
        {
            isDraggable = false;
            BoardController.Instance.placeTile(activeGrid, this);
            activeGrid.setGridType(1);
            base.triggerEffect(activeGrid, false);
        }
    }
}
