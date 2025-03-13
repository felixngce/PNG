using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    class TextStar : entityType
    {
        void onCreate()
        {

        }

        void onUpdate(double dt)
        {
            if (gameController.Instance.textDisappear == false)
            {
                MakePopUpInvisible();
            }
            else
            {
                MakePopUpVisible();
            }
        }

        private void MakePopUpVisible()
        {
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 1;
            colorClass.color = color;
        }

        private void MakePopUpInvisible()
        {
            colorComponentType colorClass = getComponent<colorComponentType>();
            colorType color = colorClass.color;
            color.a = 0;
            colorClass.color = color;
        }
    }
}
