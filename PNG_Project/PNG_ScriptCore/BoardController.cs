using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public class boardController
    {
        private entityType[] lEntities;
        private entityType[] rEntities;

        private board lBoard;
        private board rBoard;

        void onControllerCreate()
        {

            //lEntities = [3, 4, 5];

            //
            lBoard = new board();
            rBoard = new board();

            //Populate each grid with it's position
        }
        //void onCreate()
        //{
        //    getReferencedEntities(ref entities);
        //    boards = new board[2];
        //    //boards[0] = entities[2].getComponent<board>();
        //    //boards[1] = entities[3].getComponent<board>();

        //    //boards[0].entity.getComponent<positionComponentType>().pos = new vector2DType(0, 0);
        //}

        //void onUpdate(double dt)
        //{

        //}
    }
}
