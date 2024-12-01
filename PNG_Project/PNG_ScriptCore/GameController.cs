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
        }

        void onUpdate(double dt)
        {
            

        }
    }
}
