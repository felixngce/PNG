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

        public static boardController instance;

        public static boardController Instance
        {
            get
            {
                if (instance == null)
                {
                    instance = new boardController();
                }
                return instance;
            }
        }

        public boardController() 
        {
            //onControllerCreate();
        }

        void onControllerCreate()
        {
            lEntities = new entityType[9];
            lEntities[0] = new entityType(internalCall.getReferencedEntity(3, 0));
            lEntities[1] = new entityType(internalCall.getReferencedEntity(4, 0));
            lEntities[2] = new entityType(internalCall.getReferencedEntity(5, 0));
            lEntities[3] = new entityType(internalCall.getReferencedEntity(6, 0));
            lEntities[4] = new entityType(internalCall.getReferencedEntity(7, 0));
            lEntities[5] = new entityType(internalCall.getReferencedEntity(8, 0));
            lEntities[6] = new entityType(internalCall.getReferencedEntity(9, 0));
            lEntities[7] = new entityType(internalCall.getReferencedEntity(10, 0));
            lEntities[8] = new entityType(internalCall.getReferencedEntity(11, 0));

            for (int i = 0; i < 9; i++) 
            {
                Console.WriteLine(lEntities[i].entityID.ToString());
            }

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
