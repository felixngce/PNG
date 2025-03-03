using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class Libra8 : entityType
    {
        void onCreate()
        {
            BoardController.Instance.initializeGrids("Libra8");
        }

        void onUpdate(double dt)
        {
            //To put scene Specific code Here. Like next Scene, cusomed transition etc..

        }
    }
}
