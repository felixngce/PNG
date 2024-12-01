using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class gameController : entityType
    {
        void onCreate()
        {
            new boardController();
            //new inputHandler();
        }

        void onUpdate(double dt)
        {
            

        }
    }
}
