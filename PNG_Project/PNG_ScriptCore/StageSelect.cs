using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class StageSelect : entityType
    {
        entityType[] backBtn;
        positionComponentType backBtnPos;

        void onCreate()
        {
            getReferencedEntities(ref backBtn);
            backBtnPos = backBtn[0].getComponent<positionComponentType>();
        }

        void onUpdate(double dt)
        {
            //inputType.getCurMousePos(out vector2DType mousePos);
            //getTextureSize(out vector2DType textureSize);
            //if (Utility.isAonB(mousePos, backBtnPos.pos, textureSize.x, textureSize.y))
            //{
            //    ToggleBtnHighlight(true);

            //    if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
            //    {
            //        audioType.playSFX("Restart");
            //        UIController.Instance.Backto();
            //    }
            //}
            //else
            //{
            //    ToggleBtnHighlight(false);
            //}
        }

        private void ToggleBtnHighlight(bool highlight)
        {

        }
    }
}
