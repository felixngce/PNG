using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class UndoBtn : entityType
    {
        void onCreate()
        {
            getTextureSize(out textureSize);
            btnState = btnStateType.kUnavailable;
            hoverSound = false;
        }

        void onUpdate(double dt)
        {
            //At pause state, cant press restart
            if (gameController.Instance.getPauseMenuState() != gameController.pauseMenuStateType.kPlaying) return;
            if (gameController.Instance.getIsChecking()) return;
            if (BoardController.Instance.getIsTileMoving()) return;

            #region update state of btn
            if (moveManagerType.Instance.isUndoable())
            {
                inputType.getCurMousePos(out vector2DType mousePos);
                if (Utility.isAonB(mousePos, getComponent<positionComponentType>().pos.position, textureSize.x, textureSize.y))
                {
                    btnState = btnStateType.kHover;
                }
                else
                {
                    btnState = btnStateType.kActive;
                }
            }
            else
            {
                btnState = btnStateType.kUnavailable;
            }
            #endregion

            updateBtnTexture(btnState);
            if (btnState == btnStateType.kHover)
            {
                if (!hoverSound)
                {
                    audioType.playSFX("UIHover");
                    hoverSound = true;
                }
                if (inputType.isMouseClicked(mouse.kMOUSE_BUTTON_LEFT))
                {
                    moveManagerType.Instance.undo();
                    audioType.playSFX("UndoButton");
                }
            }
            else
            {
                hoverSound = false;
            }
        }

        private void updateBtnTexture(btnStateType curState)
        {
            string texName = null;
            switch (curState)
            {
                case btnStateType.kUnavailable:
                    texName = "Undo_Button_Disabled";
                    break;
                case btnStateType.kActive:
                    texName = "Undo_Btn";
                    break;
                case btnStateType.kHover:
                    texName = "Undo_Btn_Glow";
                    break;
            }

            textureComponentType tileTex = getComponent<textureComponentType>();
            textureType newTex = tileTex.texture;
            newTex.textureName = texName;
            tileTex.texture = newTex;
        }

        private vector2DType textureSize;
        private enum btnStateType
        {
            kUnavailable,
            kActive,
            kHover
        }
        btnStateType btnState;
        private bool hoverSound = false;
    }
}
