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
        public static gameController Instance;

        void onCreate()
        {
            if (Instance == null)
            {
                Instance = this;
            }

            new boardController();
            //new inputHandler();
        }

        void onUpdate(double dt)
        {
            
        }

        public void handleWin()
        {
            Console.WriteLine("WIN");
        }
    }
}
