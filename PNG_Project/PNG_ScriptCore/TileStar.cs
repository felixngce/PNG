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
        protected bool isEnabled = true;

        private entityType[] refEntity = null;
        protected override void onCreate()
        {
            base.onCreate();
            getReferencedEntities(ref refEntity);
        }

        protected override void onUpdate(double dt)
        {
            if(!isEnabled) { return; }
            base.onUpdate(dt);

            {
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
