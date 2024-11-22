using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    internal static class internalCall
    {
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void positionComponentGetData(ulong entityID, out vector2DType position);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void positionComponenSetData(ulong entityID, ref vector2DType position);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void xformComponentGetData(ulong entityID, out xFormType position);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static void xformComponentSetData(ulong entityID, ref xFormType position);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal extern static bool entityHasComponent(ulong entityID, Type componentType);
    }
}
