using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class boardController : entityType
    {
        private entityType[] entities;
        private board[] boards;

        void onCreate()
        {
            getReferencedEntities(ref entities);
            boards = new board[2];
            //boards[0] = entities[2].getComponent<board>();
            //boards[1] = entities[3].getComponent<board>();

            //boards[0].entity.getComponent<positionComponentType>().pos = new vector2DType(0, 0);
        }

        void onUpdate(double dt)
        {

        }
    }
}
