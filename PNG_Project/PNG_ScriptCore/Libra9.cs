using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    /// <summary>
    ///  Level 9 to be removed from actual levels
    /// </summary>
    public class Libra9 : entityType
    {
        void onCreate()
        {
            BoardController.Instance.initializeGrids("Libra9");
        }

        void onUpdate(double dt)
        {
            //To put scene Specific code Here. Like next Scene, custom transition etc..
        }
    }
}
