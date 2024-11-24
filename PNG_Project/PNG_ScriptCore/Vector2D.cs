using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public struct vector2DType
    {
        public float x;
        public float y;

        public vector2DType(float X, float Y) { this.x = X; this.y = Y; }
    }

    public struct xFormType
    {
        public vector2DType scale;
        public float rotation;
    }
}
