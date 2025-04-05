using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal class moveType
    {
        public moveType(Tile tile, ref boardGrid grid) {
            this.tile = tile;
            this.grid = grid;
        }

        public void execute()
        {
            tile.triggerEffect(grid, true);
        } 
        
        public void undo()
        {
            tile.undo(grid);
            gameController.Instance.undoTileUsed();
            gameController.Instance.setRestartBtnGlow(false);
        }

        protected Tile tile = null;
        protected boardGrid grid = null;
    }

    //internal class crackedMoveType : moveType
    //{
        //public crackedMoveType(Tile tile, ref boardGrid grid) : base(tile, ref grid)
        //{
            //this.tile = tile;
            //this.grid = grid;
        //}

        //public override void execute()
        //{
            //TileCracked tileCracked = tile as TileCracked;
            //tileCracked.breakTile();
        //}

        //public override void undo()
        //{
            //TileCracked tileCracked = tile as TileCracked;
            //tileCracked.reverseBreakTile();
        //}
    //}

    internal class moveManagerType
    {
        public void addMove(moveType move)
        {
            move.execute();

            //If not empty and not the last cmd
            //Remove all cmd after the currentIndex, making newCmd the latest
            if (moveHistory.Count() != 0 && currentIndex < moveHistory.Count() - 1)
            {
                moveHistory.RemoveRange(currentIndex + 1, moveHistory.Count() - currentIndex - 1);
            }
            moveHistory.Add(move);
            currentIndex++;
        }

        public void resetMoveHistory()
        {
            moveHistory.Clear();
            currentIndex = -1;
        }

        public void undo()
        {
            if (isUndoable())
            {
                moveHistory[currentIndex--].undo();
            }
        }

        public bool isUndoable()
        {
            return currentIndex != -1;
        }

        public void redo()
        {
            if (currentIndex < moveHistory.Count() - 1){
                moveHistory[++currentIndex].execute();
            }
        }

        public static moveManagerType Instance
        {
            get
            {
                if (instance == null)
                {
                    instance = new moveManagerType();
                }
                return instance;
            }
        }
        
        private List<moveType> moveHistory = new List<moveType>();
        private int currentIndex = -1;
        private moveManagerType() { }
        private static moveManagerType instance;
    }
}
