using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace png
{
    public static class factoryType
    {
        public static ulong loadPrefab(string prefabName)
        {
            return internalCall.loadPrefab(prefabName);
        }
    }
}
