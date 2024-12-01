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
        private boardController boardController;

        void onCreate()
        {
            boardController = new boardController();
        }

        void onUpdate()
        {

        }
    }
}
