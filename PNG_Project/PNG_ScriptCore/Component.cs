using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public abstract class baseComponentType
    {
        public entityType entity { get; set; }
    }

    public class positionComponentType : baseComponentType
    {
        public vector2DType pos
        {
            get
            {
                internalCall.positionComponentGetData(entity.entityID, out vector2DType position);
                return position;
            }
            set
            {
                internalCall.positionComponenSetData(entity.entityID, ref value);
            }
        }
    }

    public class xformComponentType : baseComponentType
    {
        public xFormType transform
        {
            get
            {
                internalCall.xformComponentGetData(entity.entityID, out xFormType transform);
                return transform;
            }
            set
            {
                internalCall.xformComponentSetData(entity.entityID, ref value);
            }
        }
    }
}
