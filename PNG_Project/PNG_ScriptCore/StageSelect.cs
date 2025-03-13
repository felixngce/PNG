using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class StageSelect : entityType
    {
        entityType[] entities;
        entityType backBtn;
        entityType blackTint;
        positionComponentType backBtnPos;

        bool entering = true;

        void onCreate()
        {
            getReferencedEntities(ref entities);
            backBtn = entities[0];
            backBtnPos = backBtn.getComponent<positionComponentType>();

            blackTint = entities[1];
            colorComponentType colorClass = blackTint.getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 1;
            colorClass.color = color;
        }

        void onUpdate(double dt)
        {
            if (entering)
            {
                // Fade in
                FadeIn(dt);
            }
        }

        private void FadeIn(double dt)
        {
            colorComponentType colorClass = blackTint.getComponent<colorComponentType>();
            colorType color = colorClass.color;

            color.a -= (float)(dt / 0.5); // Fade in
            if (color.a <= 0)
            {
                color.a = 0;
                entering = false;
            }
            colorClass.color = color;
        }
    }
}
