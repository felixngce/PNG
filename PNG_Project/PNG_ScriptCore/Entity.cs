using System;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using static png.entityType;

namespace png
{
    public class entityType
    {
        internal entityType()
        {
            entityID = 0;
        }
        internal entityType(ulong newEntityID)
        {
            entityID = newEntityID;
        }

        public readonly ulong entityID;

        public bool hasComponent<T>() where T : baseComponentType, new()
        {
            Type componentType = typeof(T);
            return internalCall.entityHasComponent(entityID, componentType);
        }

        public T getComponent<T>() where T : baseComponentType, new()
        {
            if (!hasComponent<T>())
                return null;
            else
            {
                return new T() { entity = this };
            }
        }
    }


}
